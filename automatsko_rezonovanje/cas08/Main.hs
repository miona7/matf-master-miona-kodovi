module Main where

import System.Environment (getArgs)
import qualified Data.Map as Map
import qualified Data.Set as Set
import Data.List (find, sortOn)

type Atom = Int
type Literal = Int
type Clause = [Literal]
type CNF = [Clause]
type Valuation = Map.Map Int Bool

literalValue :: Valuation -> Literal -> Maybe Bool
literalValue v l = fmap (\b -> if l > 0 then b else not b) (Map.lookup (abs l) v)

-- klauza je zadovoljena ako se bar jedan od literala interpretira kao True
clauseSatisfied :: Valuation -> Clause -> Bool
clauseSatisfied v c = any (== Just True) [literalValue v l | l <- c]

clauseConflict :: Valuation -> Clause -> Bool
clauseConflict v = all (\l -> literalValue v l == Just False)

hasConflict :: Valuation -> CNF -> Bool
hasConflict v = any (clauseConflict v)

unitLiteral :: Valuation -> Clause -> Maybe Literal
unitLiteral v c 
    | clauseSatisfied v c = Nothing
    | otherwise = case unassigned of
        [l] -> Just l
        _ -> Nothing
    where
        unassigned = [l | l <- c, literalValue v l == Nothing]

findUnitLiteral :: Valuation -> CNF -> Maybe Literal
findUnitLiteral _ [] = Nothing
findUnitLiteral v (c:cs) = case unitLiteral v c of
    Just l -> Just l
    Nothing -> findUnitLiteral v cs 

assignLiteral :: Literal -> Valuation -> Valuation
assignLiteral l v = Map.insert (abs l) (l > 0) v

pureLiterals :: CNF -> [Literal]
pureLiterals cnf = sortOn (abs) $ pureTrueLiterals ++ pureFalseLiterals
    where
        trueLiterals = Set.fromList [l | c <- cnf, l <- c, l > 0]
        falseLiterals = Set.fromList [abs l | c <- cnf, l <- c, l < 0]

        pureTrueLiterals = Set.toList $ Set.difference trueLiterals falseLiterals
        pureFalseLiterals = map negate $ Set.toList $ Set.difference falseLiterals trueLiterals

nextAtom :: Int -> Valuation -> Maybe Atom
nextAtom n v = find (\l -> literalValue v l == Nothing) [1..n]

-- DPLL algoritam
-- Početna valuacija dobija vrednosti čistih literala (jednom na početku), a zatim se u svakom koraku:
-- 1. proverava konflikt -> ako postoji, vraća Nothing;
-- 2. traži jedinični literal -> ako postoji, propagira ga i nastavlja;
-- 3. ako je formula zadovoljena (sve klauze tačne), vraća trenutnu valuaciju (optimizacija);
-- 4. inače bira sledeći nedodeljeni atom i grana se na True i False.
solve :: CNF -> Int -> Maybe Valuation
solve cnf n = dpll initVal
    where
        initVal = foldr assignLiteral Map.empty (pureLiterals cnf) 
        dpll v 
            | hasConflict v cnf = Nothing
            | Just literal <- findUnitLiteral v cnf = dpll $ assignLiteral literal v
            | all (clauseSatisfied v) cnf = Just v -- optimizacija -> ako su sve klauze zadovoljenje resnje je ponekad parcijalna valuacija, tj nemamo vrednosti za sve promenljive u resenju
            | Just atom <- nextAtom n v = case dpll (Map.insert atom True v) of
                Just sol -> Just sol
                Nothing -> dpll (Map.insert atom False v)
            | otherwise = Just v

splitClauses :: [Literal] -> CNF
splitClauses [] = []
splitClauses literals = clause : splitClauses remaining
    where
        clause = takeWhile (/= 0) literals
        remaining = drop 1 $ dropWhile (/= 0) literals

parseDimacs :: String -> (Int, CNF)
parseDimacs text = 
    let 
        linesText = lines text -- [String]
        tokens = map words linesText -- [[String]]
        header = concat $ filter (\t -> head t == "p") tokens -- [String]
        count = read $ header !! 2

        literals = map read $ concat $ filter (\t -> head t /= "p" && head t /= "c") tokens -- [Int]
        cnf = splitClauses literals
    in (count, cnf)

formatSolution :: Maybe Valuation -> String
formatSolution Nothing = "UNSAT\n"
formatSolution (Just valuation) = "SAT\n" ++ res ++ " 0\n"
    where
        res = unwords $ map show [if val then a else negate a | (a, val) <- Map.toList valuation]

writeSolution :: FilePath -> Maybe Valuation -> IO ()
writeSolution file val = 
    let sol = formatSolution val 
    in writeFile file sol

main :: IO ()
main = do
    args <- getArgs

    case args of
        [filePath] -> do
            input <- readFile filePath
            let (count, cnf) = parseDimacs input
            let valuation = solve cnf count
            writeSolution "model.out" valuation
        _ -> putStrLn "Usage: ./Main filePath"

    {-
    let val = Map.fromList [(1, True), (2, False)]

    print $ literalValue val 1 -- Just True
    print $ literalValue val (-1) -- Just False
    print $ literalValue val (-2) -- Just True
    print $ literalValue val 3 -- Nothing
    print $ literalValue Map.empty 1 -- Nothing

    print "-----"

    let c1 = [1, -2, 3] -- l1 je True, -l2 je True -> zadovoljena
    let c2 = [-1, 2, 3] -- -l1 je False, l2 je False, l3 je Nothing -> nije zadovoljena, ali nije ni konflikt
    let c3 = [-1, 2] -- -l1 je False, l2 je False -> SVI netačni -> konflikt!

    print $ clauseSatisfied val c1 -- True
    print $ clauseSatisfied val c2 -- False
    print $ clauseConflict val c2  -- False
    print $ clauseConflict val c3  -- True

    print "-----"

    let cnfOk  = [[1, 3], [-1, 2, 3]]
    let cnfBad = [[1, 3], [-1, 2]] -- druga klauza je u konfliktu
    print $ hasConflict val cnfOk -- False
    print $ hasConflict val cnfBad -- True

    print "-----"

    print $ unitLiteral val [-1, 2, 3] -- Just 3  (-1 je False, 2 je False, 3 je Nothing)
    print $ unitLiteral val [1, 3] -- Nothing (već zadovoljena jer je 1 True)
    print $ unitLiteral val [-1, 3, -4] -- Nothing (dva nedodeljena literala)
    print $ unitLiteral val [-1, 2] -- Nothing (svi su False -> konflikt, nema nedodeljenog)

    print "-----"

    let cnfWithUnit = [[1, 4], [-1, 3, 4], [-1, 2, -3]]
    let cnfNoUnit = [[1, 3, 4], [-1, 2, 3, 4]]
    print $ findUnitLiteral val cnfWithUnit -- Just (-3)
    print $ findUnitLiteral val cnfNoUnit -- Nothing

    print "-----"

    print $ assignLiteral 3 val -- fromList [(1,True),(2,False),(3,True)]
    print $ assignLiteral (-3) val -- fromList [(1,True),(2,False),(3,False)]
    print $ assignLiteral (-1) val -- fromList [(1,False),(2,False)]

    print "-----"

    -- 4) pureLiterals: (p1 v ~p2) ^ (p1 v p3) ^ (~p2 v ~p3)
    -- literali: 1, -2, 3, -3 -> čisti su 1 (p1) i -2 (~p2)
    let cnfExample = [[1, -2], [1, 3], [-2, -3]]
    print $ pureLiterals cnfExample -- [1, -2]

    print "-----"

    print $ nextAtom 4 val -- Just 3
    print $ nextAtom 2 val -- Nothing

    print "-----"

    -- (p1 v p2) ^ (~p1 v p2) ^ (p1 v ~p2) -> zadovoljiva
    let satCnf = [[1, 2], [-1, 2], [1, -2]]
    print $ solve satCnf 2

    -- p1 ^ ~p1 -> nezadovoljiva (Nothing)
    let unsatCnf = [[1], [-1]]
    print $ solve unsatCnf 1

    print "-----"

    print $ splitClauses [1, -2, 0, 3, 4, -1, 0, -3, 0] -- [[1, -2], [3, 4, -1], [-3]]
    -}
module Main where

import qualified Data.Map as Map
import qualified Data.Set as Set
import Data.Maybe (fromMaybe)

type Valuation = Map.Map Int Bool
type AtomSet = Set.Set Int

data Formula = TRUE
    | FALSE
    | Var Int
    | Not Formula
    | And Formula Formula
    | Or Formula Formula
    | Imp Formula Formula
    | Iff Formula Formula
    deriving (Eq)

instance Show Formula where
    show TRUE = "T"
    show FALSE = "F"
    show (Var n) = "p" ++ show n
    show (Not f) = "~" ++ show f
    show (And f g) = "(" ++ show f ++ " & " ++ show g ++ ")"
    show (Or f g) = "(" ++ show f ++ " | " ++ show g ++ ")" 
    show (Imp f g) = "(" ++ show f ++ " -> " ++ show g ++ ")"
    show (Iff f g) = "(" ++ show f ++ " <-> " ++ show g ++ ")"

complexity :: Formula -> Int
complexity TRUE = 0
complexity FALSE = 0
complexity (Var _) = 0
complexity (Not f) = 1 + complexity f
complexity (And f g) = 1 + complexity f + complexity g
complexity (Or f g) = 1 + complexity f + complexity g
complexity (Imp f g) = 1 + complexity f + complexity g
complexity (Iff f g) = 1 + complexity f + complexity g

substitute :: Formula -> Formula -> Formula -> Formula
substitute f wath with
    | f == wath = with
substitute TRUE _ _ = TRUE
substitute FALSE _ _ = FALSE
substitute (Var n) _ _ = Var n
substitute (Not f) wath with = Not (substitute f wath with)
substitute (And f g) wath with = And (substitute f wath with) (substitute g wath with)
substitute (Or f g) wath with = Or (substitute f wath with) (substitute g wath with)
substitute (Imp f g) wath with = Imp (substitute f wath with) (substitute g wath with)
substitute (Iff f g) wath with = Iff (substitute f wath with) (substitute g wath with)

evaluate :: Formula -> Valuation -> Bool
evaluate TRUE _ = True
evaluate FALSE _ = False
evaluate (Var n) v = fromMaybe False (Map.lookup n v)
-- Map.lookup n v trazi kljuc n u mapi v i vraca Maybe Bool:
-- 1) Just True ili Just False ako promenljiva postoji u valuaciji
-- 2) Nothing ako promenljiva nije u valuaciji
-- fromMaybe (podrazumevana vr.) ... pretvara Maybe Bool u obican Bool: 
-- 1) Nothing u podrazumevani False; 
-- 2) inace zadrzava pronadjenu vrednost (True ili False)
evaluate (Not f) v = not $ evaluate f v
evaluate (And f g) v = evaluate f v && evaluate g v
evaluate (Or f g) v = evaluate f v || evaluate g v
evaluate (Imp f g) v = not $ evaluate f v || evaluate g v
evaluate (Iff f g) v = evaluate f v == evaluate g v

atoms :: Formula -> AtomSet
atoms TRUE = Set.empty
atoms FALSE = Set.empty
atoms (Var n) = Set.singleton n
atoms (Not f) = atoms f
atoms (And f g) =  Set.union (atoms f) (atoms g)
atoms (Or f g) = Set.union (atoms f) (atoms g)
atoms (Imp f g) = Set.union (atoms f) (atoms g)
atoms (Iff f g) = Set.union (atoms f) (atoms g)

initialValuation :: Formula -> Valuation
initialValuation f = Map.fromList [(n, False) | n <- Set.toAscList $ atoms f]

-- F F F 
-- T F F 
-- F T F
-- T T F
-- F F T
-- ...
next :: Valuation -> Maybe Valuation
next v = helper (Map.keys v) v
    where
        -- ako smo potrosili sve promenljive i prenos i dalje traje (svaka je True), nema sledece valuacije
        helper [] _ = Nothing 
        helper (x:xs) v
            -- ako je trenutna vrednost promenljive x True, resetuje se na False i nastavlja se dalje na xs (prenos ide na sledecu promenljivu)
            | v Map.! x = helper xs (Map.insert x False v)
            -- ako je promenljiva x bila False, postavlja se na True, zaustavlja se prenos i vraca se azurirana map.
            | otherwise = Just (Map.insert x True v) 

allValuations :: Formula -> [Valuation]
allValuations f = generate (initialValuation f)
    where
        generate v = v : case (next v) of
            Nothing -> []
            Just v' -> generate v'

isSatisfiable :: Formula -> Maybe Valuation
isSatisfiable f = checkSat f (allValuations f)
    where
        checkSat f [] = Nothing
        checkSat f (v:vs) = if (evaluate f v) then (Just v) else (checkSat f vs)

table :: Formula -> String
                            -- za svaku valuaciju pravi jedan red
table f = unlines (header : map printRow (allValuations f))
    where
        as = Set.toAscList (atoms f)
        -- prvi red tabele
        header = unwords ["p" ++ show a | a <- as] ++ " | " ++ show f

        printRow v = unwords [if value then "1 " else "0 " | (_, value) <- Map.toAscList v]
                     ++ " | " ++ (if evaluate f v then "1" else "0")

main :: IO ()
main = do
    let f = Or (And (Var 0) (Var 1)) (Not (Var 0))
    print f

    print $ complexity f

    let f1 = substitute f (Var 0) (Or (Var 2) (Var 3))
    print f1

    let v = Map.fromList [(0, True), (1, True)]
    print $ evaluate f v

    let as = atoms f
    print as

    let initV = initialValuation f 
    print initV

    let allVals = allValuations f
    print allVals

    print $ isSatisfiable f

    let unsat = And (Var 0) (Not (Var 0))
    print $ isSatisfiable unsat

    putStr $ table f
module Tableau 
    ( RuleType(..)
    , Tableau(..)
    , classifyFormula
    , isClosedBranch
    , buildTableau
    , prettyTableau
    ) where

import Data.List (nub)
import Parser (Formula(..))

-- vrsta pravila tabloa:
-- 1. Alpha ima dve komponente koje ostaju u istoj grani
-- 2. Beta ima dve komponente koje razdvajaju granu u dve mogucnosti
-- 3. LiteralRule oznacava formulu koja se vise ne moze razloziti
data RuleType = Alpha Formula Formula
    | Beta Formula Formula
    | LiteralRule
    deriving (Eq, Show)

-- stablo analitickog tabloa:
-- 1. Closed cuva zatvorenu granu i razlog zatvaranja
-- 2. Open cuva preostale formule otvorene grane
-- 3. AlphaNode ima jednu podgranu, a BetaNode ima dve podgrane
data Tableau = Closed [Formula] String
    | Open [Formula]
    | AlphaNode Formula Tableau
    | BetaNode Formula Tableau Tableau
    deriving (Eq, Show)

-- klasifikacija po Smalijanovim alfa i betaa pravilima
classifyFormula :: Formula -> RuleType
classifyFormula f = 
    case f of
        Not (Not a)   -> Alpha a a
        And a b       -> Alpha a b
        Not (Or a b)  -> Alpha (Not a) (Not b)
        Not (Imp a b) -> Alpha a (Not b)
        Iff a b       -> Alpha (Imp a b) (Imp b a)
        
        Or a b        -> Beta a b
        Not (And a b) -> Beta (Not a) (Not b)
        Imp a b       -> Beta (Not a) b
        Not (Iff a b) -> Beta (And a (Not b)) (And (Not a) b)

        -- T, F i promenljive su literali i vise ih ne treba razlagati
        _             -> LiteralRule

-- trazi kontradikciju u grani: FALSE ili istovremeno f i ~f
findContradiction :: [Formula] -> Maybe String
findContradiction fs
    | FALSE `elem` fs = Just "Contained constant F (FALSE)"
    | otherwise = go fs
    where
        go [] = Nothing
        go (x:xs) 
            -- ako se u listi nalazi Not x, isti literal i njegova negacija su kontradikcija
            | Not x `elem` fs = Just ("Contradiction: " ++ show x ++ " and " ++ show (Not x))
            | otherwise = go xs

-- grana je zatvorena kada findContradiction vrati razlog zatvaranja
isClosedBranch :: [Formula] -> Bool
isClosedBranch fs = 
    case findContradiction fs of
        Just _  -> True
        Nothing -> False

-- izbor prve formule koju jos treba razloziti
-- literali se preskacu i ostaju u preostaloj grani
pickDecomposable :: [Formula] -> Maybe (Formula, RuleType, [Formula])
pickDecomposable [] = Nothing
pickDecomposable (f:fs) = 
    case classifyFormula f of
        LiteralRule -> case pickDecomposable fs of
            Nothing               -> Nothing
            Just (g, rule, rest') -> Just (g, rule, f : rest')
        rule -> Just (f, rule, fs)

-- rekurzivno konstruiše analiticki tablo za pocetnu listu formula
buildTableau :: [Formula] -> Tableau
buildTableau initialFs = go (nub initialFs)
    where
        go branchFs = 
            case findContradiction branchFs of
                -- u grani postoji kontradikcija, pa se grana odmah zatvara
                Just reason -> Closed branchFs reason
                Nothing -> case pickDecomposable branchFs of
                    -- sve formule su literalne i nema kontradikcije: grana je otvorena
                    Nothing -> Open branchFs
                    -- alfa komponenti dodaju se u istu granu
                    Just (f, Alpha a b, rest) -> AlphaNode f (go (nub (rest ++ [a, b])))
                    -- beta pravilo pravi levu i desnu granu kao dve mogucnosti
                    Just (f, Beta a b, rest) -> BetaNode f (go (nub (rest ++ [a]))) (go (nub (rest ++ [b])))

-- formira hijerarhijski tekstualni prikaz stabla tabloa
prettyTableau :: Tableau -> String
prettyTableau = go ""
    where
        go indent (Closed _ reason)       = indent ++ "+-- [CLOSED] " ++ reason
        go indent (Open fs)               = indent ++ "+-- [OPEN] Remaining: " ++ show fs
        go indent (AlphaNode f child)     = indent ++ "[alpha] " ++ show f ++ "\n" ++ go (indent ++ "  ") child
        go indent (BetaNode f left right) = indent ++ "[beta] " ++ show f ++ "\n" ++ go (indent ++ "  ") left ++ "\n" ++ go (indent ++ "  ") right
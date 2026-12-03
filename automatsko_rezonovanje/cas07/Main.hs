module Main where

type Clause = [Literal] -- disjunkcija literala
type NormalForm = [Clause] -- konjukcija klauza 

data Literal = Literal Bool String

instance Show Literal where
    show (Literal True s) = s
    show (Literal False s) = "~" ++ s    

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

simplify :: Formula -> Formula
simplify TRUE = TRUE
simplify FALSE = FALSE
simplify (Var n) = Var n
simplify (Not f) = Not (simplify f)
simplify (And f g) = case (simplify f, simplify g) of
    (FALSE, _) -> FALSE
    (_, FALSE) -> FALSE
    (TRUE, g') -> g'
    (f', TRUE) -> f'
    (f', g') -> And f' g'
simplify (Or f g) = case (simplify f, simplify g) of
    (TRUE, _) -> TRUE
    (_, TRUE) -> TRUE
    (FALSE, g') -> g'
    (f', FALSE) -> f'
    (f', g') -> Or f' g'
-- simplify (Imp f g) = Or (Not f) g
simplify (Imp f g) = case (simplify f, simplify g) of
    (FALSE, _) -> TRUE
    (_, TRUE) -> TRUE
    (TRUE, g') -> g'
    (f', FALSE) -> Not f'
    (f', g') -> Imp f' g'
simplify (Iff f g) = And (Imp f g) (Imp g f)

nnf :: Formula -> Formula
nnf TRUE = TRUE
nnf FALSE = FALSE
nnf (Var n) = Var n
nnf (Not f) = nnfNot f
nnf (And f g) = And (nnf f) (nnf g)
nnf (Or f g) = Or (nnf f) (nnf g)
nnf (Imp f g) = Or (nnfNot f) (nnf g)
nnf (Iff f g) = Or (And (nnf f) (nnf g)) (And (nnfNot f) (nnfNot g))

nnfNot :: Formula -> Formula
nnfNot TRUE = FALSE
nnfNot FALSE = TRUE
nnfNot (Var n) = Not (Var n)
nnfNot (Not f) = nnf f
nnfNot (And f g) = Or (nnfNot f) (nnfNot g)
nnfNot (Or f g) = And (nnfNot f) (nnfNot g)
nnfNot (Imp f g) = And (nnf f) (nnfNot g)
nnfNot (Iff f g) = And (Or (nnfNot f) (nnfNot g)) (Or (nnf f) (nnf g)) 

atomName :: Int -> String
atomName n = "p" ++ show n

cross :: NormalForm -> NormalForm -> NormalForm
cross f g = [p ++ q | p <- f, q <- g]

cnfFromNnf :: Formula -> NormalForm
cnfFromNnf TRUE = [] -- prazna konjunkcija = tautologija
cnfFromNnf FALSE = [[]] -- konjunkcija sa praznom klauzom = kontradikcija
cnfFromNnf (Var n) = [[Literal True (atomName n)]]
cnfFromNnf (Not (Var n)) = [[Literal False (atomName n)]] -- nije (Not f) jer je f-la vec u nnf, pa negacija moze da stoji samo uz literal
cnfFromNnf (And f g) = cnfFromNnf f ++ cnfFromNnf g
cnfFromNnf (Or f g) = cross (cnfFromNnf f) (cnfFromNnf g)

negateLiteral :: Literal -> Literal
negateLiteral (Literal pol name) = Literal (not pol) name

freshSubstitution :: Int -> (Literal, Int)
freshSubstitution n = (Literal True ("s" ++ show n), n + 1)

-- tseitinBinary :: Formula -> Formula -> Int -> (Literal -> Literal -> Literal -> NormalForm) -> (Literal, Int, NormalForm)
-- tseitinBinary 

-- tseitinRec :: Formula -> Int -> (Literal, Int, NormalForm)
-- tseitinRec

-- tseitin :: Formula -> NormalForm
-- tseitin

main :: IO ()
main = do
    let f = Or (And (Var 0) TRUE) (Imp FALSE (Var 1))
    print $ simplify f

    let f1 = Or (Not (Imp (Var 0) (And (Var 1) (Var 2)))) (Var 3)
    print $ nnf f1

    let l = Literal False "l"
    print l

    print $ atomName 3

    let g1 = [[Literal True "p0"], [Literal True "p1"]]
    let g2 = [[Literal True "p2"], [Literal True "p3"]]
    print $ cross g1 g2

    let f2 = Or (Var 0) (And (Not (Var 1)) (Var 2))
    print $ cnfFromNnf f2
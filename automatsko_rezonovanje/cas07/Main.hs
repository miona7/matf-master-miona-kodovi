module Main where

type Clause = [Literal] -- disjunkcija literala
type NormalForm = [Clause] -- konjukcija klauza 

data Literal = Literal Bool String

instance Show Literal where
    show (Literal pol name) = if pol then name else "~" ++ name
    -- show (Literal True s) = s
    -- show (Literal False s) = "~" ++ s    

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
simplify (Not f) = case (simplify f) of
    TRUE -> FALSE
    FALSE -> TRUE
    f' -> Not f'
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
-- simplify (Imp f g) = simplify $ Or (Not f) g
simplify (Imp f g) = case (simplify f, simplify g) of
    (FALSE, _) -> TRUE
    (_, TRUE) -> TRUE
    (TRUE, g') -> g'
    (f', FALSE) -> Not f'
    (f', g') -> Imp f' g'
-- simplify (Iff f g) = simplify $ And (Imp f g) (Imp g f)
simplify (Iff f g) = case (simplify f, simplify g) of
    (f', TRUE) -> f'
    (TRUE, g') -> g'
    (f', FALSE) -> Not f'
    (FALSE, g') -> simplify (Not g')
    (f', g') -> Iff f' g'

nnf :: Formula -> Formula
nnf TRUE = TRUE
nnf FALSE = FALSE
nnf (Var n) = Var n
nnf (Not f) = nnfNot f
nnf (And f g) = And (nnf f) (nnf g)
nnf (Or f g) = Or (nnf f) (nnf g)
nnf (Imp f g) = Or (nnfNot f) (nnf g)
-- nnf (Iff f g) = Or (And (nnf f) (nnf g)) (And (nnfNot f) (nnfNot g))
nnf (Iff f g) = And (Or (nnfNot f) (nnf g)) (Or (nnf f) (nnfNot g))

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
-- cnfFromNnf f = cnfFromNnf (nnf f) - ne bi smelo da dodje ovde ako je formula u nnf-u

cnf :: Formula -> NormalForm
cnf = cnfFromNnf . nnf . simplify

negateLiteral :: Literal -> Literal
negateLiteral (Literal pol name) = Literal (not pol) name

freshSubstitution :: Int -> (Literal, Int)
freshSubstitution n = (Literal True ("s" ++ show n), n + 1)

-- Primenjuje Tseitinovu transformaciju na binarni logički veznik (npr. And, Or, Imp, Iff) nad podformulama `left` i `right`.
-- Parametri:
--   left  : leva podformula
--   right : desna podformula
--   count : trenutni brojač za generisanje novih pomoćnih promenljivih
--   fun   : funkcija koja za (noviLiteral, leviLiteral, desniLiteral) pravi
--           KNF klauze za ekvivalenciju: noviLiteral <-> (leviLiteral <op> desniLiteral)
-- Rezultat:
--   (nextLit, nextCount, allClauses) gde je:
--     nextLit    : literal pomoćne promenljive koja predstavlja celu binarnu podformulu
--     nextCount  : uvećan brojač spreman za naredne pomoćne promenljive
--     allClauses : sve KNF klauze (iz leve grane, desne grane i novog veznika)
tseitinBinary :: Formula -> Formula -> Int -> (Literal -> Literal -> Literal -> NormalForm) -> (Literal, Int, NormalForm) 
tseitinBinary left right count fun = 
    -- 1. Rekurzivno transformiši levu podformulu počevši od `count`.
    -- Dobijamo literal koji je predstavlja (`leftLit`), ažurirani brojač (`countAfterLeft`)
    -- i sve klauze generisane unutar leve podformule (`leftClauses`)
    let (leftLit, countAfterLeft, leftClauses) = tseitinRec left count

        -- 2. Rekurzivno transformiši desnu podformulu, ali prosledi `countAfterLeft`
        -- kako nova pomoćna promenljiva ne bi dobila isti broj kao neka iz leve grane
        (rightLit, countAfterRight, rightClauses) = tseitinRec right countAfterLeft

        -- 3. Napravi novu pomoćnu promenljivu (`nextLit`) koja će predstavljati
        -- ceo binarni izraz (left <op> right) i dobij sledeći slobodan broj (`nextCount`)
        (nextLit, nextCount) = freshSubstitution countAfterRight

        -- 4. Generiši KNF klauze koje povezuju novi literal `nextLit` sa literalima
        -- leve i desne podformule (`leftLit` i `rightLit`)
        newClauses = fun nextLit leftLit rightLit 

        -- 5. Spoji sve klauze u jednu konjunkciju (listu klauza):
        -- prvo klauze iz leve podformule, zatim iz desne, pa nove klauze za ovaj veznik
        allClauses = leftClauses ++ rightClauses ++ newClauses
    in 
        -- Vrati literal koji predstavlja celu podformulu, novi brojač i sve prikupljene klauze.
        (nextLit, nextCount, allClauses)

-- Rekurzivno primenjuje Tseitinovu transformaciju na proizvoljnu iskaznu formulu `f`,
-- počevši od slobodnog broja `count` za pomoćne promenljive.
-- Vraća trojku: (lit, nextCount, clauses) gde je:
--   lit       : literal koji predstavlja zadatu formulu `f`
--   nextCount : ažurirani brojač pomoćnih promenljivih
--   clauses   : sve KNF klauze nastale transformacijom formule `f`
tseitinRec :: Formula -> Int -> (Literal, Int, NormalForm)
-- 1. Konstanta TRUE: nema novih promenljivih ni klauza
-- tseitinRec TRUE count = (Literal True "T", count, [])

-- 1. Konstanta TRUE: uvodi novu pomoćnu promenljivu i jediničnu klauzu koja je postavlja na tačno
tseitinRec TRUE count =
    let (nextLit, nextCount) = freshSubstitution count
    in (nextLit, nextCount, [[nextLit]])

-- 2. Konstanta FALSE:  
-- tseitinRec FALSE count = (Literal True "F", count, [])

-- 2. Konstanta FALSE: uvodi novu pomoćnu promenljivu i jediničnu klauzu sa njenom negacijom
tseitinRec FALSE count =
    let (nextLit, nextCount) = freshSubstitution count
    in (nextLit, nextCount, [[negateLiteral nextLit]])

-- 3. Prosta iskazna promenljiva (atom): ne uvodi se nova pomoćna promenljiva
--    niti nove klauze — samo vraćamo literal za taj atom i nepromenjen brojač
tseitinRec (Var n) count = (Literal True (atomName n), count, [])

-- 4. Negacija podformule `f`:
--    - Prvo rekurzivno obradimo podformulu `f` sa trenutnim brojačem `count`
--    - Dobijamo literal `lit` koji predstavlja `f`, novi brojač `nextCount` i sve klauze `clauses` nastale unutar `f`
--    - Pošto je `~f` logička negacija od `f`, ne treba nam nova pomoćna promenljiva —
--      dovoljno je da obrnemo polaritet dobijenog literala pomoću `negateLiteral lit`
tseitinRec (Not f) count = 
    let (lit, nextCount, clauses) = tseitinRec f count
    in (negateLiteral lit, nextCount, clauses)

-- 5. Binarni veznici (And, Or, Imp, Iff):
--    Svaki delegiramo na `tseitinBinary` uz odgovarajuću funkciju za generisanje KNF klauza za taj veznik
tseitinRec (And f g) count = tseitinBinary f g count andClauses
    where 
        -- s <-> (a & b)  ===  (~s | a) & (~s | b) & (s | ~a | ~b)
        andClauses s a b = 
            [ [negateLiteral s, a]
            , [negateLiteral s, b]
            , [s, negateLiteral a, negateLiteral b]    
            ]

tseitinRec (Or f g) count = tseitinBinary f g count orClauses
    where
        -- s <-> (a | b) === (~s | a | b) & (~a | s) & (~b | s)
        orClauses s a b = 
            [ [negateLiteral s, a, b]
            , [negateLiteral a, s]
            , [negateLiteral b, s]
            ]

tseitinRec (Imp f g) count = tseitinBinary f g count impClauses
    where
        -- s <-> (a -> b) === (~s | ~a | b) & (a | s) & (~b | s)
        impClauses s a b = 
            [ [negateLiteral s, negateLiteral a, b]
            , [a, s]
            , [negateLiteral b, s]
            ]

tseitinRec (Iff f g) count = tseitinBinary f g count iffClauses
    where 
        -- s <-> (a <-> b) === (~s | ~a | b) & (~s | ~b | a) & (a | b | s) & (~a | ~b | s)
        iffClauses s a b = 
            [ [negateLiteral s, negateLiteral a, b]
            , [negateLiteral s, negateLiteral b, a]
            , [a, b, s]
            , [negateLiteral a, negateLiteral b, s]
            ]

-- Pretvara iskaznu formulu `f` u ekvizadovoljivu konjunktivnu normalnu formu (KNF) koristeći Tseitinovu transformaciju
-- 1. Poziva `tseitinRec f 1` da rekurzivno uvede pomoćne promenljive za podformule
--    i prikupi sve klauze definicija (`clauses`), kao i literal `substitution` koji predstavlja celu formulu `f`
-- 2. Dodaje jediničnu klauzu `[substitution]` jer cela formula mora biti istinita
--    (klauze iz `clauses` same po sebi samo povezuju pomoćne promenljive sa podformulama)
tseitin :: Formula -> NormalForm
tseitin f = clauses ++ [[substitution]]
    where (substitution, _, clauses) = tseitinRec f 1

-- tseitin f =
--    let (topLit, _, clauses) = tseitinRec f 1
--    in [topLit] : clauses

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

    let f3 = Iff (Imp (Var 0) (Not (Var 1))) (Not (And (Var 2) (Var 3)))
    print $ tseitin f3
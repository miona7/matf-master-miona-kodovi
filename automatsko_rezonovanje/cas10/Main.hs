import qualified Data.Set as Set
import Data.Set (Set)
import qualified Data.Map as Map

-- termovi oznacavaju objekte
data Term = Variable String -- promenljiva 
    | Function String [Term] -- funkcije (fja arnosti 0 je konstanta)
    deriving (Eq)

data Formula = TRUE
    | FALSE
    | Atom String [Term] -- atom je najjednostavnija fla: predikatski simbol primenjen na termove (tvrdnja o objektima)
    | Not Formula
    | And Formula Formula
    | Or Formula Formula
    | Imp Formula Formula
    | Iff Formula Formula
    | Forall String Formula
    | Exists String Formula

commaSeparated :: [String] -> String
commaSeparated [] = ""
commaSeparated [x] = x -- da ne bi imali zarez iza poslednjeg elementa
commaSeparated (x:xs) = x ++ ", " ++ commaSeparated xs

instance Show Term where
    show (Variable name) = name
    show (Function symbol []) = symbol -- ne zelimo da pise f()
    show (Function symbol args) = symbol ++ "(" ++ commaSeparated (map show args) ++ ")" 

instance Show Formula where
    show TRUE = "T"
    show FALSE = "F"
    show (Atom symbol []) = symbol -- ne zelimo da pise p()
    show (Atom symbol args) = symbol ++ "(" ++ commaSeparated (map show args) ++ ")"
    show (Not f) = "~" ++ show f
    show (And f g) = "(" ++ show f ++ " & " ++ show g ++ ")"
    show (Or f g) = "(" ++ show f ++ " | " ++ show g ++ ")"
    show (Imp f g) = "(" ++ show f ++ " -> " ++ show g ++ ")"
    show (Iff f g) = "(" ++ show f ++ " <-> " ++ show g ++ ")"
    show (Forall var f) = "A" ++ var ++ ". " ++ show f 
    show (Exists var f) = "E" ++ var ++ ". " ++ show f 
    
-- signatura (ili jezik) je skup nelogickih simbola (konstanti, funkcijskih i predikatskih simbola) zajedno sa njihovom arnošću, 
-- koji definise „recnik” specificne teorije
data Signature = Signature {
    functionArities :: Map.Map String Int,
    relationArities :: Map.Map String Int 
}

-- domen (ili univerzum) je neprazan skup svih objekata o kojima govorimo u nekoj konkretnoj interpretaciji
type Domain = Set.Set Int

-- predstavlja interpretaciju funkcija
type DomainFunction = [Int] -> Int

-- predstavlja interpretaciju predikata (relacija)
type DomainRelation = [Int] -> Bool

-- struktura (model) spaja signaturu, domen i konkretne interpretacije funkcija i relacija
data LStructure = LStructure {
    signature :: Signature,
    domain :: Domain,
    functions :: Map.Map String DomainFunction,
    relations :: Map.Map String DomainRelation
}

type Valuation = Map.Map String Int

-- vraća skup svih promenljivih koje se pojavljuju u termu
termVariables :: Term -> Set String
termVariables (Variable name) = Set.singleton name
termVariables (Function _ args) = Set.unions (map termVariables args)

-- vraća skup svih promenljivih u formuli (i slobodnih i vezanih kvantifikatorima)
allVariables :: Formula -> Set String
allVariables TRUE = Set.empty
allVariables FALSE = Set.empty
allVariables (Atom _ args) = Set.unions (map termVariables args)
allVariables (Not f) = allVariables f
allVariables (And f g) = Set.union (allVariables f) (allVariables g)
allVariables (Or f g) = Set.union (allVariables f) (allVariables g)
allVariables (Imp f g) = Set.union (allVariables f) (allVariables g)
allVariables (Iff f g) = Set.union (allVariables f) (allVariables g)
allVariables (Forall var f) = Set.insert var (allVariables f)
allVariables (Exists var f) = Set.insert var (allVariables f)

-- vraća skup slobodnih promenljivih u formuli (one koje nisu unutar opsega odgovarajućeg kvantifikatora)
freeVariables :: Formula -> Set String
freeVariables TRUE = Set.empty
freeVariables FALSE = Set.empty
freeVariables (Atom _ args) = Set.unions (map termVariables args)
freeVariables (Not f) = freeVariables f
freeVariables (And f g) = Set.union (freeVariables f) (freeVariables g)
freeVariables (Or f g) = Set.union (freeVariables f) (freeVariables g)
freeVariables (Imp f g) = Set.union (freeVariables f) (freeVariables g)
freeVariables (Iff f g) = Set.union (freeVariables f) (freeVariables g)
freeVariables (Forall var f) = Set.delete var (freeVariables f)
freeVariables (Exists var f) = Set.delete var (freeVariables f)

simplify :: Formula -> Formula
simplify TRUE = TRUE
simplify FALSE = FALSE
simplify atom@(Atom _ _) = atom
simplify (Not f) = case simplify f of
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
simplify (Imp f g) = simplify $ Or (Not f) g
simplify (Iff f g) = simplify $ And (Imp f g) (Imp g f)
simplify (Forall var f) = simplifyQuantifier Forall var f
simplify (Exists var f) = simplifyQuantifier Exists var f

simplifyQuantifier
    :: (String -> Formula -> Formula) -- konstruktor kvantifikatora
    -> String -- ime vezane promenljive
    -> Formula -- telo formule
    -> Formula
simplifyQuantifier constructor var formula
    | Set.notMember var (freeVariables $ simplify formula) = simplify formula
    | otherwise = constructor var (simplify formula)

nnf :: Formula -> Formula
nnf TRUE = TRUE
nnf FALSE = FALSE
nnf atom@(Atom _ _) = atom
nnf (Not f) = nnfNot f
nnf (And f g) = And (nnf f) (nnf g)
nnf (Or f g) = Or (nnf f) (nnf g)
nnf (Imp f g) = Or (nnfNot f) (nnf g)
nnf (Iff f g) = Or (And (nnf f) (nnf g)) (And (nnfNot f) (nnfNot g))
nnf (Forall var f) = Forall var (nnf f)
nnf (Exists var f) = Exists var (nnf f)
 
nnfNot :: Formula -> Formula
nnfNot TRUE = FALSE
nnfNot FALSE = TRUE
nnfNot atom@(Atom _ _) = Not atom
nnfNot (Not f) = nnf f
nnfNot (And f g) = Or (nnfNot f) (nnfNot g)
nnfNot (Or f g) = And (nnfNot f) (nnfNot g)
nnfNot (Imp f g) = And (nnf f) (nnfNot g)
nnfNot (Iff f g) = And (Or (nnfNot f) (nnfNot g)) (Or (nnf f) (nnf g))
nnfNot (Forall var f) = Exists var (nnfNot f)
nnfNot (Exists var f) = Forall var (nnfNot f)

freshVariableForFormulas :: Formula -> Formula -> String
freshVariableForFormulas = undefined

pullFromLeft
    :: (String -> Formula -> Formula)
    -> (Formula -> Formula -> Formula)
    -> String -> Formula -> Formula -> Formula
pullFromLeft = undefined

pullFromRight
    :: (String -> Formula -> Formula)
    -> (Formula -> Formula -> Formula)
    -> String -> Formula -> Formula -> Formula
pullFromRight = undefined

pullBinary
    :: (Formula -> Formula -> Formula)
    -> Formula -> Formula -> Formula
pullBinary = undefined

mergeQuantifiers
    :: (String -> Formula -> Formula)
    -> (Formula -> Formula -> Formula)
    -> String -> Formula -> String -> Formula -> Formula
mergeQuantifiers = undefined

pullQuantifiers :: Formula -> Formula
pullQuantifiers = undefined

prenex :: Formula -> Formula
prenex = undefined

prenexNormalForm :: Formula -> Formula
prenexNormalForm = undefined

freshFunctionSymbol :: Int -> Signature -> (String, Signature)
freshFunctionSymbol = undefined

skolemWithUniversals
    :: Formula -> Signature -> Set String
    -> (Formula, Signature)
skolemWithUniversals = undefined

skolem :: Formula -> Signature -> (Formula, Signature)
skolem = undefined

distributeOr :: Formula -> Formula -> Formula
distributeOr = undefined

cnf :: Formula -> Formula
cnf = undefined

type Clause = [Formula]
type CNF = [Clause]

toCNF :: Formula -> CNF
toCNF = undefined

main :: IO ()
main = do
    let f1 = Forall "x" (And (Atom "P" [Variable "y"]) TRUE)
    print $ simplify f1

    let f2 = Not (Forall "x" (Imp (Atom "P" [Variable "x"]) (Exists "y" (Atom "Q" [Variable "x", Variable "y"]))))
    print $ nnf f2
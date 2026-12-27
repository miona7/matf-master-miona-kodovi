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

-- proverava da li se promenljiva 'var' pojavljuje u datom termu
containsTermVariable :: Term -> String -> Bool
containsTermVariable (Variable name) var = name == var
containsTermVariable term var = Set.member var (termVariables term)

-- proverava da li se promenljiva 'var' pojavljuje u formuli;
-- 'allowBounded = True' gleda sve promenljive, a 'False' samo slobodne
containsVariable :: Formula -> String -> Bool -> Bool
containsVariable f var allowBounded
    | allowBounded = Set.member var (allVariables f)
    | otherwise = Set.member var (freeVariables f)

freshVariable :: Formula -> Term -> String
freshVariable formula term =
    head [candidate | num <- [1..]
                    , let candidate = "u" ++ show num
                    , Set.notMember candidate usedVariables]
    where
        usedVariables = Set.union (allVariables formula) (termVariables term)

substituteTerm :: Term -> String -> Term -> Term
substituteTerm term@(Variable name) var replacement
    | name == var = replacement
    | otherwise = term
substituteTerm (Function symbol args) var replacement =
    Function symbol $ map (\term -> substituteTerm term var replacement) args

-- pomoćna funkcija za supstituciju unutar kvantifikovane formule (Forall ili Exists)
-- pazimo da ne "zarobimo" slobodne promenljive iz 'replacement' u kvantifikator 'bound'
substituteQuantifier
    :: (String -> Formula -> Formula) -- konstruktor kvantifikatora (Forall ili Exists)
    -> Formula -- polazna kvantifikovana formula
    -> String -- vezana promenljiva kvantifikatora
    -> Formula -- telo kvantifikatora
    -> String -- promenljiva koju menjamo
    -> Term -- term kojim menjamo
    -> Formula
substituteQuantifier constructor quantified bound formula variable replacement
    -- ako kvantifikator već vezuje promenljivu koju menjamo, unutrašnja pojavljivanja nisu slobodna
    | bound == variable = quantified
    -- ako se 'variable' uopšte ne pojavljuje slobodno u telu formule, nema šta da se menja
    | not (containsVariable formula variable False) = quantified
    -- ako 'replacement' sadrži vezanu promenljivu 'bound', prvo preimenujemo 'bound' u svežu promenljivu
    -- da ne bi došlo do neželjenog vezivanja (capture-avoiding substitution)
    | containsTermVariable replacement bound = constructor fresh (substituteFormula renamed variable replacement)
    -- inače bezbedno nastavljamo supstituciju unutar tela
    | otherwise = constructor bound (substituteFormula formula variable replacement)
    where
        fresh = freshVariable quantified replacement
        renamed = substituteFormula formula bound (Variable fresh)

-- zamenjuje sva slobodna pojavljivanja promenljive 'var' u formuli termom 'replacement'
substituteFormula :: Formula -> String -> Term -> Formula
substituteFormula TRUE _ _ = TRUE
substituteFormula FALSE _ _ = FALSE
substituteFormula (Atom symbol args) var replacement =
    Atom symbol $ map (\term -> substituteTerm term var replacement) args
substituteFormula (Not f) var replacement = Not $ substituteFormula f var replacement
substituteFormula (And f g) var replacement =
    And (substituteFormula f var replacement) (substituteFormula g var replacement)
substituteFormula (Or f g) var replacement =
    Or (substituteFormula f var replacement) (substituteFormula g var replacement)
substituteFormula (Imp f g) var replacement =
    Imp (substituteFormula f var replacement) (substituteFormula g var replacement)
substituteFormula (Iff f g) var replacement =
    Iff (substituteFormula f var replacement) (substituteFormula g var replacement)
substituteFormula formula@(Forall var f) variable replacement =
    substituteQuantifier Forall formula var f variable replacement
substituteFormula formula@(Exists var f) variable replacement =
    substituteQuantifier Exists formula var f variable replacement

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

-- pojednostavljuje univerzalno ili egzistencijalno kvantifikovanu formulu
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
freshVariableForFormulas f g =
    head [candidate | num <- [1..]
                    , let candidate = "u" ++ show num
                    , Set.notMember candidate usedVariables]
    where
        usedVariables = Set.union (allVariables f) (allVariables g)

-- izvlaci kvantifikator ispred binarnog veznika kada se kvantifikovana podformula nalazi na levoj strani
pullFromLeft
    :: (String -> Formula -> Formula) -- konstruktor kvantifikatora
    -> (Formula -> Formula -> Formula) -- konstruktor binarnog veznika
    -> String -- ime vezane promenljive
    -> Formula -- telo levog kvantifikatora
    -> Formula -- desna podformula
    -> Formula
pullFromLeft quantifier constructor var left right
    | Set.notMember var (allVariables right) = quantifier var $ pullQuantifiers (constructor left right)
    | otherwise = quantifier fresh $ pullQuantifiers (constructor renamed right)
    where
        fresh = freshVariableForFormulas left right
        renamed = substituteFormula left var (Variable fresh)

-- izvlaci kvantifikator ispred binarnog veznika kada se kvantifikovana podformula nalazi na desnoj strani
pullFromRight
    :: (String -> Formula -> Formula)
    -> (Formula -> Formula -> Formula)
    -> String
    -> Formula -- leva podformula
    -> Formula -- telo desnog kvantifikatora
    -> Formula
pullFromRight quantifier constructor var left right
    | Set.notMember var (allVariables left) = quantifier var $ pullQuantifiers (constructor left right)
    | otherwise = quantifier fresh $ pullQuantifiers (constructor left renamed)
    where
        fresh = freshVariableForFormulas left right
        renamed = substituteFormula right var (Variable fresh)

-- poziva odgovarajuću funkciju za izvlačenje kvantifikatora iz prosleđenog binarnog veznika
pullBinary
    :: (Formula -> Formula -> Formula) -- konstruktor binarnog veznika
    -> Formula -- leva podformula
    -> Formula -- desna podformula
    -> Formula
pullBinary constructor (Forall var f) right = pullFromLeft Forall constructor var f right
pullBinary constructor (Exists var f) right = pullFromLeft Exists constructor var f right
pullBinary constructor left (Forall var f) = pullFromRight Forall constructor var left f
pullBinary constructor left (Exists var f) = pullFromRight Exists constructor var left f
pullBinary constructor left right = constructor left right

-- kombinuje dva vodeća univerzalna kvantifikatora pod konjunkcijom, odnosno
-- dva vodeća egzistencijalna kvantifikatora pod disjunkcijom
mergeQuantifiers
    :: (String -> Formula -> Formula) -- konstruktor kvantifikatora
    -> (Formula -> Formula -> Formula) -- konstruktor binarnog veznika
    -> String -- ime vezane promenljive u levoj formuli
    -> Formula -- leva formula
    -> String -- ime vezane promenljive u desnoj formuli
    -> Formula -- desna formula
    -> Formula
mergeQuantifiers quantifier constructor varLeft left varRight right =
    quantifier fresh $ pullQuantifiers (constructor leftFresh rightFresh)
    where
        fresh = freshVariableForFormulas left right
        leftFresh = substituteFormula left varLeft (Variable fresh)
        rightFresh = substituteFormula right varRight (Variable fresh)

-- prima formulu povezanu binarnim veznikom i rekurzivno izvlači kvantifikatore iz nje
pullQuantifiers :: Formula -> Formula
pullQuantifiers TRUE = TRUE
pullQuantifiers FALSE = FALSE
pullQuantifiers atom@(Atom _ _) = atom
pullQuantifiers (Not f) = Not $ pullQuantifiers f
pullQuantifiers (And f g) = case (pullQuantifiers f, pullQuantifiers g) of
    (Forall x f', Forall y g') -> mergeQuantifiers Forall And x f' y g'
    (f', g') -> pullBinary And f' g'
pullQuantifiers (Or f g) = case (pullQuantifiers f, pullQuantifiers g) of
    (Exists x f', Exists y g') -> mergeQuantifiers Exists Or x f' y g'
    (f', g') -> pullBinary Or f' g'
-- pullQuantifiers (Imp f g) = pullQuantifiers $ Or (Not f) g -- Or (Not $ pullQuantifiers f) (pullQuantifiers g)
pullQuantifiers (Imp f g) = pullBinary Imp (pullQuantifiers f) (pullQuantifiers g)
-- pullQuantifiers (Iff f g) = pullQuantifiers $ And (Imp f g) (Imp g f)
pullQuantifiers (Iff f g) = pullBinary Iff (pullQuantifiers f) (pullQuantifiers g)
pullQuantifiers (Forall var f) = Forall var $ pullQuantifiers f
pullQuantifiers (Exists var f) = Exists var $ pullQuantifiers f

prenex :: Formula -> Formula
prenex = pullQuantifiers
{-
prenex TRUE = TRUE
prenex FALSE = FALSE
prenex atom@(Atom _ _) = atom
prenex (Not f) = Not (pullQuantifiers f)
prenex (And f g) = pullBinary And (pullQuantifiers f) (pullQuantifiers g)
prenex (Or f g) = pullBinary Or (pullQuantifiers f) (pullQuantifiers g)
prenex (Imp f g) = pullBinary Imp (pullQuantifiers f) (pullQuantifiers g)
prenex (Iff f g) = pullBinary Iff (pullQuantifiers f) (pullQuantifiers g)
prenex (Forall var f) = Forall var (pullQuantifiers f)
prenex (Exists var f) = Exists var (pullQuantifiers f)
-}

prenexNormalForm :: Formula -> Formula
prenexNormalForm = prenex . nnf . simplify

-- generiše novi funkcijski simbol zadate arnosti, koji se ne pojavljuje u prosleđenoj signaturi, i vraća proširenu signaturu
freshFunctionSymbol :: Int -> Signature -> (String, Signature)
freshFunctionSymbol arity signature =
    let
        fresh = head [candidate | num <- [1..]
                    , let candidate = "f" ++ show num
                    , Map.notMember candidate (functionArities signature)
                    , Map.notMember candidate (relationArities signature)]
        newSignature = signature {
            functionArities = Map.insert fresh arity (functionArities signature)
        }
    in (fresh, newSignature)

-- skolemizuje formulu u preneks normalnoj formi
skolemWithUniversals
    :: Formula -> Signature
    -> Set String -- prethodno uvedene univerzalno kvantifikovane promenljive od kojih zavise novi Skolemovi termovi
    -> (Formula, Signature)
-- A: zapamti promenljivu i idi dalje
skolemWithUniversals (Forall var f) signature universals =
    let (f', sig') = skolemWithUniversals f signature (Set.insert var universals)
    in (Forall var f', sig')
-- E: ukloni kvantifikator i zameni var novim termom f(x1, ..., xn)
skolemWithUniversals (Exists var f) signature universals =
    let
        args = map Variable (Set.toList universals)
        (fresh, sig') = freshFunctionSymbol (length args) signature
        f' = substituteFormula f var (Function fresh args)
    in skolemWithUniversals f' sig' universals
-- nema vise kvantifikatora
skolemWithUniversals f sig _ = (f, sig)

skolem :: Formula -> Signature -> (Formula, Signature)
skolem formula signature = skolemWithUniversals formula signature (freeVariables formula)

-- za dve formule bez kvantifikatora, zadate u KNF, vraća formulu u KNF 
-- distributivnost: (f1 & f2) | g  =  (f1 | g) & (f2 | g)
distributeOr :: Formula -> Formula -> Formula
distributeOr (And f1 f2) g = And (distributeOr f1 g) (distributeOr f2 g)
distributeOr f (And g1 g2) = And (distributeOr f g1) (distributeOr f g2)
distributeOr f g = Or f g

-- matricu zadate formule prevodi u logički ekvivalentnu konjunktivnu normalnu formu, uz očuvanje univerzalnog prefiksa
cnf :: Formula -> Formula
cnf (Forall var f) = Forall var (cnf f)
cnf (And f g) = And (cnf f) (cnf g)
cnf (Or f g) = distributeOr f g
cnf f = f

type Clause = [Formula]
type CNF = [Clause]

-- formulu dobijenu funkcijom cnf predstavlja kao listu klauza
toCNF :: Formula -> CNF
toCNF = clauses . cnf
    where
        -- clauses sece po &
        clauses (Forall _ f) = clauses f -- prefiks se odbacuje
        clauses (And f g) = clauses f ++ clauses g
        clauses TRUE = []
        clauses FALSE = [[]]
        clauses f = [literals f] -- nemamo & sto znaci da je u pitanju jedna klauza

        -- literals sece po |
        literals (Or f g) = literals f ++ literals g -- skupi literale sa obe strane
        literals f = [f] -- atom ili njegova negacija

main :: IO ()
main = do

    let f1 = Forall "x" (And (Atom "P" [Variable "y"]) TRUE)
    print $ simplify f1

    let f2 = Not (Forall "x" (Imp (Atom "P" [Variable "x"])
             (Exists "y" (Atom "Q" [Variable "x", Variable "y"]))))
    print $ nnf f2

    let f3 = Forall "x" (Atom "P" [Variable "x"])
    let f4 = Atom "Q" [Variable "x"]
    print $ pullQuantifiers (And f3 f4)

    let f5 = Forall "x" (Forall "y"
                (Atom "P" [Variable "x", Variable "y"]))
    let f6 = Forall "a" (Forall "b"
                (Atom "Q" [Variable "a", Variable "b"]))
    print $ prenexNormalForm (And f5 f6)

    let f7 = Forall "x" (Exists "y" (Forall "z" (Exists "w"
            (Atom "R" [Variable "x", Variable "y", Variable "z", Variable "w"]))))
    let signature = Signature {
        functionArities = Map.empty,
        relationArities = Map.fromList [("R", 4)]
    }
    print $ fst (skolem f7 signature)

    let f8 = Forall "x" (Exists "y"
                (Or (Atom "P" [Variable "x"])
                    (And (Atom "Q" [Variable "y"])
                         (Atom "R" [Variable "x", Variable "y"]))))
    let signature8 = Signature {
        functionArities = Map.empty,
        relationArities = Map.fromList [("P", 1), ("Q", 1), ("R", 2)]
    }
    let (skolemized, extendedSignature) =
            skolem (prenexNormalForm f8) signature8
    let cnfFormula = cnf skolemized
    print cnfFormula
    print (toCNF cnfFormula)
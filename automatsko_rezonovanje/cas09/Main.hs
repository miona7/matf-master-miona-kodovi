import qualified Data.Set as Set
import Data.Set (Set)
import qualified Data.Map as Map
import Data.Maybe (fromMaybe)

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

-- proverava da li su svi funkcijski simboli u termu prisutni u signaturi i imaju tačan broj argumenata
checkTermSignature :: Term -> Signature -> Bool
checkTermSignature (Variable _) _ = True
checkTermSignature (Function symbol args) signature = 
    Map.lookup symbol (functionArities signature) == Just (length args)
    && all (\term -> checkTermSignature term signature) args

-- proverava da li su svi relacijski i funkcijski simboli u formuli usklađeni sa signaturom
checkSignature :: Formula -> Signature -> Bool
checkSignature TRUE _ = True
checkSignature FALSE _ = True
checkSignature (Atom symbol args) signature = 
    Map.lookup symbol (relationArities signature) == Just (length args)
    && all (\term -> checkTermSignature term signature) args
checkSignature (Not f) signature = checkSignature f signature
checkSignature (And f g) signature = checkSignature f signature && checkSignature g signature
checkSignature (Or f g) signature = checkSignature f signature && checkSignature g signature
checkSignature (Imp f g) signature = checkSignature f signature && checkSignature g signature
checkSignature (Iff f g) signature = checkSignature f signature && checkSignature g signature
checkSignature (Forall _ f) signature = checkSignature f signature
checkSignature (Exists _ f) signature = checkSignature f signature

-- izračunava celobrojnu vrednost terma u zadatoj strukturi i valuaciji
evaluateTerm :: Term -> LStructure -> Valuation -> Int
evaluateTerm (Variable name) _ valuation = fromMaybe (error "Variable not in valuation") (Map.lookup name valuation)
evaluateTerm (Function symbol args) structure valuation = 
    fromMaybe (error "Function not in structure") (Map.lookup symbol (functions structure)) argsList
    where
        argsList = map (\term -> evaluateTerm term structure valuation) args

-- određuje istinitosnu vrednost formule u zadatoj strukturi i valuaciji
evaluate :: Formula -> LStructure -> Valuation -> Bool
evaluate TRUE _ _ = True
evaluate FALSE _ _ = False
evaluate (Atom symbol args) structure valuation =
    fromMaybe (error "Relation not in structure") (Map.lookup symbol (relations structure)) argsList
    where
        argsList = map (\term -> evaluateTerm term structure valuation) args
evaluate (Not f) structure valuation = not $ evaluate f structure valuation
evaluate (And f g) structure valuation = evaluate f structure valuation && evaluate g structure valuation
evaluate (Or f g) structure valuation = evaluate f structure valuation || evaluate g structure valuation
evaluate (Imp f g) structure valuation = not (evaluate f structure valuation) || evaluate g structure valuation
evaluate (Iff f g) structure valuation = evaluate f structure valuation == evaluate g structure valuation
evaluate (Forall var f) structure valuation = 
    all (\value -> evaluate f structure (Map.insert var value valuation)) (Set.toList $ domain structure)
evaluate (Exists var f) structure valuation = 
    any (\value -> evaluate f structure (Map.insert var value valuation)) (Set.toList $ domain structure)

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
    
moduloFourSignature :: Signature
moduloFourSignature =
    Signature
        { functionArities = Map.fromList
            [("0", 0), ("1", 0), ("+", 2), ("*", 2)]
        , relationArities = Map.fromList
            [("even", 1), ("=", 2)]
        }

moduloFourStructure :: LStructure
moduloFourStructure =
    LStructure
        { signature = moduloFourSignature
        , domain = Set.fromList [0, 1, 2, 3]
        , functions = Map.fromList
            [ ("0", constant 0)
            , ("1", constant 1)
            , ("+", plusModuloFour)
            , ("*", timesModuloFour)
            ]
        , relations = Map.fromList
            [ ("even", isEven)
            , ("=", equals)
            ]
        }

moduloThreeStructure :: LStructure
moduloThreeStructure =
    LStructure
        { signature = moduloFourSignature
        , domain = Set.fromList [0, 1, 2]
        , functions = Map.fromList
            [ ("0", constant 0)
            , ("1", constant 1)
            , ("+", plusModuloThree)
            , ("*", timesModuloThree)
            ]
        , relations = Map.fromList
            [ ("even", isEven)
            , ("=", equals)
            ]
        }

constant :: Int -> DomainFunction
constant value [] = value
constant _ _ = error "A constant expects no arguments"

plusModuloFour :: DomainFunction
plusModuloFour [left, right] = (left + right) `mod` 4
plusModuloFour _ = error "+ expects two arguments"

timesModuloFour :: DomainFunction
timesModuloFour [left, right] = (left * right) `mod` 4
timesModuloFour _ = error "* expects two arguments"

plusModuloThree :: DomainFunction
plusModuloThree [left, right] = (left + right) `mod` 3
plusModuloThree _ = error "+ expects two arguments"

timesModuloThree :: DomainFunction
timesModuloThree [left, right] = (left * right) `mod` 3
timesModuloThree _ = error "* expects two arguments"

isEven :: DomainRelation
isEven [value] = even value
isEven _ = error "even expects one argument"

equals :: DomainRelation
equals [left, right] = left == right
equals _ = error "= expects two arguments"

formula :: Formula
formula =
    Exists "x" (And isNonzero hasOrderTwo)
    where
        x = Variable "x"
        zero = Function "0" []
        xPlusX = Function "+" [x, x]
        isNonzero = Not (Atom "=" [x, zero])
        hasOrderTwo = Atom "=" [xPlusX, zero]

substitution :: Formula
substitution =
    substituteFormula existsY "x" yPlusOne
    where
        x = Variable "x"
        y = Variable "y"
        one = Function "1" []
        yPlusOne = Function "+" [y, one]
        evenX = Atom "even" [x]
        existsY = Exists "y" (Or evenX (Not evenX))

main :: IO ()
main = do 
    let f = (Function "f" 
            [(Variable "x"), 
                (Function "g" [(Function "a" [])])
            ])
    print f

    let g = Forall "x" (Imp 
                        (Atom "P" [(Variable "x")]) 
                        (Atom "Q" [Function "f" [Variable "x"]]))
    print g

    print formula
    print (checkSignature formula moduloFourSignature)
    print (evaluate formula moduloFourStructure Map.empty)
    print (evaluate formula moduloThreeStructure Map.empty)
    print substitution
    print (evaluate substitution moduloFourStructure (Map.fromList [("y", 1)]))
    print (freeVariables substitution)
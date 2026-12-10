module Parser (Formula(..), parseFormula) where

import Data.Char (isDigit)
import Text.ParserCombinators.ReadP

-- apstraktno sintaksno stablo (AST) za iskaznu formulu
-- svakom operatoru odgovara jedan konstruktor 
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
    show TRUE      = "T"
    show FALSE     = "F"
    show (Var n)   = "p" ++ show n
    show (Not f)   = "~" ++ show f
    show (And f g) = "(" ++ show f ++ " & " ++ show g ++ ")"
    show (Or f g)  = "(" ++ show f ++ " | " ++ show g ++ ")"
    show (Imp f g) = "(" ++ show f ++ " -> " ++ show g ++ ")"
    show (Iff f g) = "(" ++ show f ++ " <-> " ++ show g ++ ")"

-- prioritet operatora, od najviseg ka najnizem: ~, &, |, ->, <-> 

-- ulazni String pretvara u AST ili vraca korisnicku gresku ako formula nije potpuno prepoznata
parseFormula :: String -> Either String Formula
parseFormula input =
    -- zadrzavaju se samo parsiranja koja su potrosila ceo ulaz (ostatak je "")
    -- ReadP vraca moguce rezultate jer parsiranje moze imati vise alternativa
    case [formula | (formula, "") <- readP_to_S parser input] of
        []       -> Left ("Invalid propositional formula: " ++ input)
        -- uobicajeno postoji samo jedno potpuno parsiranje
        -- ako ih ima vise, poslednji rezultat se uzima kao gotova formula
        formulas -> Right (last formulas)
        
    where
        parser = skipSpaces *> iffParser <* skipSpaces <* eof

-- chainr1 povezuje iste operatora desno-asocijativno:
-- a <-> b <-> c se tumaci kao a <-> (b <-> c)
iffParser :: ReadP Formula
iffParser = chainr1 implicationParser (Iff <$ symbol "<->")

-- a -> b -> c se tumaci kao a -> (b -> c)
implicationParser :: ReadP Formula
implicationParser = chainr1 disjunctionParser (Imp <$ symbol "->")

-- chainl1 povezuje iste operatora levo-asocijativno:
-- a | b | c se tumaci kao (a | b) | c.
disjunctionParser :: ReadP Formula
disjunctionParser = chainl1 conjunctionParser (Or <$ symbol "|")

-- a & b & c se tumaci kao (a & b) & c.
conjunctionParser :: ReadP Formula
conjunctionParser = chainl1 negationParser (And <$ symbol "&")

-- primer ~~p se rekurzijom parsira kao Not (Not (Var p))
-- <++ je ReadP alternativa koja favorizuje prvi uspeh i prebacuje se na atomicParser tek kada negacija ne uspe
negationParser :: ReadP Formula
negationParser = (symbol "~" *> (Not <$> negationParser)) <++ atomicParser

-- AtomicFormula je najmanja celina: T, F, promenljiva ili zagrade
atomicParser :: ReadP Formula
atomicParser = (TRUE <$ symbol "T") 
    <++ (FALSE <$ symbol "F")
    <++ variableParser
    -- zagrade se ne cuvaju u AST-u; samo omogucavaju promenu prioriteta
    -- izmedju njih parser ponovo dozvoljava najnizi operator <->
    <++ between (symbol "(") (symbol ")") iffParser

-- promenljive moraju imati oblik pN, gde je N niz jedne ili vise cifara
-- munch1 nalazi sve cifre, char 'p' im obavezno prethodi, a read pretvara String cifara u Int
variableParser :: ReadP Formula
variableParser = lexeme $ do
    _ <- char 'p'
    digits <- munch1 isDigit
    return (Var (read digits))

-- symbol pored samog stringa operatora takođe koristi lexeme, pa razmaci posle operatora ne moraju zasebno da se navode
symbol :: String -> ReadP String
symbol = lexeme . string

-- lexeme prvo izvrsava prosledjeni parser, a zatim potrosi sve razmake koji slede iz njega
-- na taj nacin razmaci mogu da se pojave oko tokena
lexeme :: ReadP a -> ReadP a
lexeme p = p <* skipSpaces
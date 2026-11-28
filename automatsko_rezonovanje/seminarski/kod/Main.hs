module Main where

import Parser (Formula(..), parseFormula)
import Tableau (Tableau(..), buildTableau, prettyTableau)

-- proverava da li je tablo potpuno zatvoren (svaka grana zatvorena)
isTableauClosed :: Tableau -> Bool
isTableauClosed (Closed _ _)     = True
isTableauClosed (Open _)         = False
isTableauClosed (AlphaNode _ t)  = isTableauClosed t
isTableauClosed (BetaNode _ l r) = isTableauClosed l && isTableauClosed r

-- ispituje da li je formula zadovoljiva preko tabloa za phi
checkSatisfiable :: Formula -> (Bool, Tableau)
checkSatisfiable phi = let tab = buildTableau [phi] in (not (isTableauClosed tab), tab)

main :: IO ()
main = do
    let sampleInput = "((p1 | ~p2) & p2) -> p1"
    case parseFormula sampleInput of
        Left err -> putStrLn ("Error parsing formula: " ++ err)
        Right phi -> do
            let (isSat, satTab)      = checkSatisfiable phi
                (isNotSat, tautTab)  = checkSatisfiable (Not phi)
                isUnsat              = not isSat
                isTaut               = not isNotSat
            putStrLn ("Input formula: " ++ show phi)
            putStrLn ("Satisfiable: " ++ show isSat)
            putStrLn ("Unsatisfiable: " ++ show isUnsat)
            putStrLn ("Tautology: " ++ show isTaut)

            putStrLn "\nTableau for phi:"
            putStrLn (prettyTableau satTab)

            putStrLn "\nTableau for ~phi:"
            putStrLn (prettyTableau tautTab)
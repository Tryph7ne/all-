import Text.Printf

prod3 :: Int -> Int -> Int -> Int
prod3 x y z = x * y * z

main :: IO ()
main = do
let resultat = prod3 1 3 4

printf "le resultat est %d\n" resultat
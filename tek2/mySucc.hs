import Text.Printf

mySucc :: Int -> Int
mySucc a = a + 1

main :: IO ()
main = do
    let x = mySucc 5
    printf "Le successeur de 5 est %d\n" x

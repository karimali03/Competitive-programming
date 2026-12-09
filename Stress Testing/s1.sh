# ./s1.sh gen brut sol
trap 'rm -f $1 $2 $3 out ans' EXIT
for f in $1 $2 $3; do g++ -O2 $f.cpp -o $f || exit; done
for ((i=1;;i++)); do
    ./$1 $i > in; ./$2 < in > ans; ./$3 < in > out
    diff -w out ans > /dev/null || { echo "WA $i"; cat in; echo; echo "got: $(cat out)  exp: $(cat ans)"; break; }
done
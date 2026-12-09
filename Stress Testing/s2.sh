# ./s2.sh gen brut sol chk
trap 'rm -f $1 $2 $3 $4 out ans' EXIT
for f in $1 $2 $3 $4; do g++ -O2 $f.cpp -o $f || exit; done
for ((i=1;;i++)); do
    ./$1 $i > in; ./$2 < in > ans; ./$3 < in > out
    ./$4 in out ans || { echo "WA $i"; cat in; echo; echo "got: $(cat out)  exp: $(cat ans)"; break; }
done
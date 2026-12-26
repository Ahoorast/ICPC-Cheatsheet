# bash t.sh   (needs gen.cpp, brute.cpp, sol.cpp)
# gen gets the test number: use mt19937 rnd(atoi(argv[1]))
for f in gen brute sol; do
  g++ -O2 -std=c++17 $f.cpp -o $f || exit
done
rm -f stat
for ((i = 1; i <= 1000; i++)); do
  ./gen $i > in
  ./brute < in > ans || { echo "brute RE"; exit; }
  # no /usr/bin/time? use: time timeout 5 ./sol ... and drop the stat lines
  /usr/bin/time -a -o stat -f "%e sec %M KB" timeout 5 ./sol < in > out
  code=$?
  echo "$i: $(tail -1 stat)"
  [ $code = 124 ] && { echo TLE; exit; }
  [ $code != 0 ] && { echo RE; exit; }
  diff -bB ans out || { echo "WA, see in"; exit; }
done
echo "OK, slowest: $(sort -n stat | tail -1)"

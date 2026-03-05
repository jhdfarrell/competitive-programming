NAME="a"
g++ "$NAME.cpp" -o $NAME --std=c++14

"./$NAME" < "${NAME}_sample1.in" > "${NAME}_sample1.my"
diff -w "${NAME}_sample1.out" "${NAME}_sample1.my"

"./$NAME" < "${NAME}_sample2.in" > "${NAME}_sample2.my"
diff -w "${NAME}_sample2.out" "${NAME}_sample2.my"

"./$NAME" < "${NAME}_sample3.in" > "${NAME}_sample3.my"
diff -w "${NAME}_sample3.out" "${NAME}_sample3.my"

"./$NAME" < "${NAME}_sample4.in" > "${NAME}_sample4.my"
diff -w "${NAME}_sample4.out" "${NAME}_sample4.my"

"./$NAME" < "${NAME}_sample5.in" > "${NAME}_sample5.my"
diff -w "${NAME}_sample5.out" "${NAME}_sample5.my"

echo finished_comparison

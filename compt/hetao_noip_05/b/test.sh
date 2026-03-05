NAME=""
g++ "$NAME.cpp" -o $NAME --std=c++14
"./$NAME" < "$NAME_sample1.in" > "$NAME_sample1.my"
diff -w "$NAME_sample1.out" "$NAME_sample1.my"
"./$NAME" < "$NAME_sample2.in" > "$NAME_sample2.my"
diff -w "$NAME_sample2.out" "$NAME_sample2.my"
"./$NAME" < "$NAME_sample3.in" > "$NAME_sample3.my"
diff -w "$NAME_sample3.out" "$NAME_sample3.my"
"./$NAME" < "$NAME_sample4.in" > "$NAME_sample4.my"
diff -w "$NAME_sample4.out" "$NAME_sample4.my"
echo finished_comparison

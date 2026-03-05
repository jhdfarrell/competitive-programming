g++ c.cpp -o c --std=c++14
./c < c_sample1.in > c_sample1.my
./c < c_sample2.in > c_sample2.my
./c < c_sample3.in > c_sample3.my
./c < c_sample4.in > c_sample4.my
./c < c_sample5.in > c_sample5.my
diff -w c_sample1.my c_sample1.out
diff -w c_sample2.my c_sample2.out
diff -w c_sample3.my c_sample3.out
diff -w c_sample4.my c_sample4.out
diff -w c_sample5.my c_sample5.out
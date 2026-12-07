set xlabel "Month"
set ylabel "Temperature"
set xrange [0:13]
plot "fukuitemp.txt" u 1:2 w linesp, "fukuitemp.txt" u 1:3 w linesp
#!/usr/bin/bash
rm -f exe_tests && 
  rm -f *.csv &&
  g++ -o exe_tests tests.cpp -O2 -Wall && 
  ./exe_tests &&
  python3 plot.py

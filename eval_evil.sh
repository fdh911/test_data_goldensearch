#!/usr/bin/bash
rm -f exe_evil && g++ -o exe_evil evil.cpp -lm -O2 && ./exe_evil

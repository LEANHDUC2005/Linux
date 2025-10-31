#!/bin/bash
echo -n "Nhap ten bai tap:"
read ex
echo -n "Nhap file dau ra:"
read out_ex
gcc $ex -o $out_ex
./$out_ex

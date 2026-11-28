#!/bin/bash

for file in mc16a_TOPQ1_*; do
    mv "$file" "${file/mc16a_TOPQ1_/mc16a_TOPQ1_mujets_}"
done


for file in mc16d_TOPQ1_*; do
    mv "$file" "${file/mc16d_TOPQ1_/mc16d_TOPQ1_mujets_}"
done


for file in mc16e_TOPQ1_*; do
    mv "$file" "${file/mc16e_TOPQ1_/mc16e_TOPQ1_mujets_}"
done

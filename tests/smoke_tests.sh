#!/bin/bash
set -e
./file_explorer <<EOF
pwd
mkdir testdir
cd testdir
touch a.txt
ls
search a.txt
cd ..
cp -r testdir copy_testdir
mv copy_testdir moved_testdir
rm -r testdir
rm -r moved_testdir
exit
EOF
echo "SMOKE OK"
	

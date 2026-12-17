#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"
g++ -std=c++17 server.cpp password.cpp -o password_checker
./password_checker

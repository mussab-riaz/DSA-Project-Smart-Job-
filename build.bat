@echo off
title SmartHire Build and Run

echo ====================================
echo       SMART HIRE BUILD SYSTEM
echo ====================================

echo.
echo Building HTTP Backend...

g++ -std=c++17 -Iinclude server.cpp src/AppState.cpp src/binarysearch.cpp src/candidate.cpp src/Graph.cpp src/InsertionSort.cpp src/LinearSearch.cpp src/mergesort.cpp src/PriorityQueue.cpp src/Queue.cpp src/QuickSort.cpp src/Stack.cpp src/bst-search.cpp src/Treetraversal.cpp -o smarthire_server.exe -lws2_32

if %errorlevel% neq 0 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

echo.
echo BUILD SUCCESSFUL!
echo Starting SmartHire Backend...

echo.
start "" http://127.0.0.1:8080

smarthire_server.exe

pause
# BST-AVL-Splay-Trees

## Overview
This project implements multiple binary tree data structures in C++, including Binary Search Trees (BST), AVL Trees, and Splay Trees. The implementation supports dynamic insertion, deletion, rotations, and self-balancing behavior.

A comprehensive testing suite is included to validate correctness, balance properties, and structural integrity of each tree type.

## Purpose
The goal of this project is to explore and compare different binary tree structures and their behaviors. It focuses on how self-balancing trees maintain efficiency through rotations and restructuring.

## Technologies Used
- C++
- Object-Oriented Programming
- Recursion
- Standard Template Library (STL)

## Features
- Binary Search Tree (BST) implementation
- AVL Tree with automatic height balancing
- Splay Tree with root-adjusting rotations
- Tree rotations (left and right)
- Insert and remove operations
- Height tracking and validation
- Deep copy support via assignment operator

## Testing & Validation
A custom testing framework is included to ensure correctness across all tree types.

Tests include:
- Assignment operator (deep copy validation)
- AVL balancing after insertion and removal
- BST ordering property validation
- Splay tree behavior (new node becomes root)
- Height correctness verification
- Edge case testing (empty trees, single-node trees)
- Randomized testing using controlled random generators

The test suite uses randomized inputs to simulate realistic usage and ensure robustness. :contentReference[oaicite:0]{index=0}

## Project Structure
- `fleet.h / fleet.cpp` → Core tree implementation
- `Ship` class → Node representation
- `Tester` class → Automated testing framework
- `main.cpp` → Runs all test cases

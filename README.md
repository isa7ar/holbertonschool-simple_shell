# Simple Shell

## Description

Simple Shell is a basic UNIX command interpreter
written in C as part of the Holberton School curriculum.

## Compilation

gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

Interactive mode:

./hsh

Non-interactive mode:

echo "/bin/ls" | ./hsh

## Learning Objectives

- Understand how a UNIX shell works.
- Understand processes, PID and PPID.
- Create processes using fork.
- Execute programs using execve.
- Handle environment variables and PATH.
- Manage memory and handle errors.
- Understand system calls and EOF.

## Authors

See the AUTHORS file.

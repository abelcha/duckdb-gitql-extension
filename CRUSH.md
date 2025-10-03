# CRUSH.md - DuckDB GitQL Extension

## Build Commands
- `make debug` - Build the extension in debug mode
- `make release` - Build the extension in release mode
- `make clean` - Clean build artifacts

## Test Commands
- `make test` - Run all tests
- `make test_debug` - Run tests in debug mode
- `ctest -R <test_name>` - Run a specific test

## Code Style Guidelines

### C++ Conventions
- Use snake_case for variables and functions
- Use PascalCase for classes and structs
- Use SCREAMING_SNAKE_CASE for constants and macros
- Include guards: `#pragma once` preferred over `#ifndef`

### Imports and Includes
- Group includes: standard library, then third-party, then local
- Use angle brackets for system includes: `#include <iostream>`
- Use quotes for local includes: `#include "my_header.hpp"`

### Error Handling
- Use exceptions for exceptional conditions
- Return error codes for expected failures
- Use `DUCKDB_API` for public API functions

### Naming Conventions
- Functions: `verb_noun()` (e.g., `parse_query()`)
- Classes: `Noun` (e.g., `QueryParser`)
- Variables: descriptive names (e.g., `parsed_query` not `pq`)

### Formatting
- 4 spaces indentation
- Line length: 120 characters maximum
- Opening braces on same line: `if (condition) {`

### Types
- Use `auto` when type is obvious
- Prefer `std::string` over `char*`
- Use smart pointers (`unique_ptr`, `shared_ptr`) appropriately

## GitQL-Specific Features
- `git_commits(repo_path)` - Query git commits with columns: hash, author_name, author_email, message
- `gql_execute(repo_path, query)` - Execute GQL-like SQL queries on git data (placeholder implementation)

## DuckDB Integration
- Uses libgit2 for git repository access via pkg-config
- Follows DuckDB extension patterns and conventions
- Supports table functions for streaming git data
- Compatible with standard SQL operations (WHERE, LIMIT, etc.)

## Dependencies
- libgit2 (detected via pkg-config)
- DuckDB extension framework
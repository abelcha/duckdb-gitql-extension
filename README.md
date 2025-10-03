# DuckDB GitQL Extension

This extension provides Git Query Language (GQL) functionality for DuckDB, allowing you to query git repositories using SQL.

## Features

- `git_commits(repo_path)` - Query git commits as a table
- `gql_execute(repo_path, query)` - Execute GQL queries (placeholder implementation)

## Building

```bash
make debug  # or make release
```

## Usage

```sql
-- Load the extension
INSTALL gitql;
LOAD gitql;

-- Query commits from a git repository
SELECT * FROM git_commits('/path/to/git/repo') LIMIT 5;

-- Execute a GQL query (placeholder)
SELECT gql_execute('/path/to/git/repo', 'SELECT * FROM commits LIMIT 5');
```

## Tables

### commits
- `hash` (VARCHAR): Commit hash
- `author_name` (VARCHAR): Author name
- `author_email` (VARCHAR): Author email
- `message` (VARCHAR): Commit message

## Based on

This extension is inspired by [GitQL](https://github.com/AmrDeveloper/GQL), a SQL-like query language for Git repositories.

## Status

This is a work-in-progress implementation. The current version provides basic commit querying functionality using libgit2.
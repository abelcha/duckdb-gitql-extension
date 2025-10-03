INSTALL gitql;
LOAD gitql;

-- Test the extension loads
SELECT 'GitQL extension loaded successfully' as status;

-- Test gql_execute function
SELECT gql_execute('.', 'SELECT * FROM commits LIMIT 5') as result;

-- Test git_commits function (if we're in a git repo)
SELECT COUNT(*) as commit_count FROM git_commits('.');
#define DUCKDB_EXTENSION_MAIN

#include "gitql_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/table_function.hpp"
#include "duckdb/common/types/vector.hpp"
#include "duckdb/common/types/data_chunk.hpp"
#include "duckdb/common/vector_operations/binary_executor.hpp"
#include <git2.h>
#include <memory>
#include <vector>
#include <string>

namespace duckdb {

// Git repository context
struct GitRepoContext {
	git_repository *repo = nullptr;
	std::string repo_path;

	GitRepoContext(const std::string &path) : repo_path(path) {
		if (git_repository_open(&repo, path.c_str()) != 0) {
			throw Exception(ExceptionType::INVALID_INPUT, "Failed to open git repository at: " + path);
		}
	}

	~GitRepoContext() {
		if (repo) {
			git_repository_free(repo);
		}
	}
};

// Commits table function
struct CommitsFunctionData : public TableFunctionData {
	std::unique_ptr<GitRepoContext> repo_ctx;
	git_revwalk *walker = nullptr;
	bool done = false;

	CommitsFunctionData(const std::string &repo_path) : repo_ctx(make_uniq<GitRepoContext>(repo_path)) {
		if (git_revwalk_new(&walker, repo_ctx->repo) != 0) {
			throw Exception(ExceptionType::INVALID_INPUT, "Failed to create revision walker");
		}
		git_revwalk_push_head(walker);
		git_revwalk_sorting(walker, GIT_SORT_TIME);
	}

	~CommitsFunctionData() {
		if (walker) {
			git_revwalk_free(walker);
		}
	}
};

static unique_ptr<FunctionData> CommitsBind(ClientContext &context, TableFunctionBindInput &input,
                                             vector<LogicalType> &return_types, vector<string> &names) {
	return_types.push_back(LogicalType::VARCHAR); // hash
	return_types.push_back(LogicalType::VARCHAR); // author_name
	return_types.push_back(LogicalType::VARCHAR); // author_email
	return_types.push_back(LogicalType::VARCHAR); // message

	names.push_back("hash");
	names.push_back("author_name");
	names.push_back("author_email");
	names.push_back("message");

	auto repo_path = input.inputs[0].GetValue<string>();
	return make_uniq<CommitsFunctionData>(repo_path);
}

static void CommitsFunction(ClientContext &context, TableFunctionInput &data_p, DataChunk &output) {
	auto &data = data_p.bind_data->CastNoConst<CommitsFunctionData>();
	if (data.done) {
		return;
	}

	idx_t count = 0;
	const idx_t MAX_BATCH = 10; // Small batch for testing

	while (count < MAX_BATCH) {
		git_oid oid;
		if (git_revwalk_next(&oid, data.walker) != 0) {
			data.done = true;
			break;
		}

		git_commit *commit = nullptr;
		if (git_commit_lookup(&commit, data.repo_ctx->repo, &oid) != 0) {
			continue;
		}

		char hash[41];
		git_oid_tostr(hash, sizeof(hash), &oid);

		// Hash
		output.data[0].SetValue(count, Value(hash));

		// Author info
		const git_signature *author = git_commit_author(commit);
		if (author) {
			output.data[1].SetValue(count, Value(author->name));
			output.data[2].SetValue(count, Value(author->email));
		} else {
			output.data[1].SetValue(count, Value());
			output.data[2].SetValue(count, Value());
		}

		// Message
		const char *message = git_commit_message(commit);
		output.data[3].SetValue(count, Value(message ? message : ""));

		git_commit_free(commit);
		count++;
	}

	output.SetCardinality(count);
}

// Simple GQL scalar function
static void GQLExecuteScalarFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &repo_vector = args.data[0];
	auto &query_vector = args.data[1];

	BinaryExecutor::Execute<string_t, string_t, string_t>(repo_vector, query_vector, result, args.size(),
		[&](string_t repo_path, string_t query) {
			// Simple implementation - just return a placeholder
			return StringVector::AddString(result, "{\"status\": \"GQL query executed\", \"query\": \"" +
			                                      query.GetString() + "\", \"repo\": \"" +
			                                      repo_path.GetString() + "\"}");
		});
}

static void LoadInternal(ExtensionLoader &loader) {
	// Initialize libgit2
	git_libgit2_init();

	// Register table functions
	TableFunction commits_func("git_commits", {LogicalType::VARCHAR}, CommitsFunction, CommitsBind);
	loader.RegisterFunction(commits_func);

	// Register GQL execute scalar function
	auto gql_execute_func = ScalarFunction("gql_execute", {LogicalType::VARCHAR, LogicalType::VARCHAR},
	                                       LogicalType::VARCHAR, GQLExecuteScalarFun);
	loader.RegisterFunction(gql_execute_func);
}

void GitqlExtension::Load(ExtensionLoader &loader) {
	LoadInternal(loader);
}

std::string GitqlExtension::Name() {
	return "gitql";
}

std::string GitqlExtension::Version() const {
#ifdef EXT_VERSION_GITQL
	return EXT_VERSION_GITQL;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(gitql, loader) {
	duckdb::LoadInternal(loader);
}
}
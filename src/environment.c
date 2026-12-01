#include <string.h>
#include <stdlib.h>

#include "environment.h"


enum ParseResult {
	PARSE_RESULT_CURRENT_DIR = 0, // "."
	PARSE_RESULT_PARENT_DIR, // ".."
	PARSE_RESULT_INNER_DIR, // "any"
	PARSE_RESULT_SEPARATOR, // "/"
};

enum ParseResult parseDir(char* dir, char** end, char** name) {
	char* sep = strchr(dir, '/');
	*end = sep + 1;
	if (sep == dir) {
		return PARSE_RESULT_SEPARATOR;
	}
	if (strncmp(dir, ".", sep - dir) == 0) {
		return PARSE_RESULT_CURRENT_DIR;
	}
	if (strncmp(dir, "..", sep -dir) == 0) {
		return PARSE_RESULT_PARENT_DIR;
	}
	*name = calloc(sep - dir, sizeof(char));
	strncpy(*name, dir, sep - dir);
	return PARSE_RESULT_INNER_DIR;
}

void parent(char* path) {
	if (!path) return;
	long length = strlen(path);
	while (path[length - 1] != '/') {
		path[length - 1] = '\0';
		path = realloc(path, length - 1);
		length--;
	}
}

void concatPath(char* path, char* rhs) {
	long length = strlen(path);
	if (path[length - 1] != '/') {
		strcat(path, "/");
	}
	strcat(path, rhs);
}

void changeDir(struct environment* env, char* dir) {
	char* name = NULL;
	enum ParseResult result;
	do {
		result = parseDir(dir, &dir, &name);
		switch (result) {
		case PARSE_RESULT_SEPARATOR:
			memset(env->path, 0, PATH_MAX);
			strcpy(env->path, "/");
			break;
		case PARSE_RESULT_PARENT_DIR:
			parent(env->path);
			break;
		case PARSE_RESULT_INNER_DIR:
			concatPath(env->path, name);
		case PARSE_RESULT_CURRENT_DIR:
			break;
		}
	} while(*dir);

}
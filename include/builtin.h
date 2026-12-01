#ifndef _BUILTIN_H
#define _BUILTIN_H


typedef int (*builtin_fn)(int argc, char** argv);

int __exit(int argc, char** argv);
int __clear(int argc, char** argv);

#endif // !_BUILTIN_H
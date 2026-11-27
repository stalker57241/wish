#ifndef _OPT_H
#define _OPT_H


struct Options {
	int i;
};

struct Options parseOptions ( int argc, const char* const argv [ ] );

#endif /* _OPT_H */
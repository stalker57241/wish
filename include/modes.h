#ifndef _WISH_MODES_H
#define _WISH_MODES_H

#define MODE_NORMAL 0
#define MODE_COMMAND 1
#define MODE_ACTION 2
#define MODE_VISUAL 3
#define MODE_RUNTIME 4
#define MODE_MAX 5


struct _Mode_ {
	const char* name;
};

const struct _Mode_* getModes ( void );
const char* getModeName ( int idx );
#endif /* _WISH_MODES_H */
#ifndef _WISH_MODES_H
#define _WISH_MODES_H


#define MODE_MAX 3


struct _Mode_ {
	const char* name;
};

const struct _Mode_* getModes ( void );

#endif /* _WISH_MODES_H */
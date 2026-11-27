#include "modes.h"

const struct _Mode_ modes [ MODE_MAX] = {
	/*	"MODENAME" 	*/
	{	"NORMAL",	},
	{	"COMMAND",	},
	{	"VISUAL",	}
};

const struct _Mode_* getModes ( void )
{
	return modes;
}

const char* getModeName ( int idx ) {
	return modes [ idx].name;
} 
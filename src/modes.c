#include "modes.h"

const struct _Mode_ modes [ MODE_MAX] = {
	/*MODE_INDEX =		"MODENAME" 	*/
	[MODE_NORMAL] = {	"NORMAL",	},
	[MODE_COMMAND] = {	"COMMAND",	},
	[MODE_ACTION] = {	"ACTION",	},
	[MODE_VISUAL] = {	"VISUAL",	},
	[MODE_RUNTIME] = {	"RUNTIME",	},
};

const struct _Mode_* getModes ( void )
{
	return modes;
}

const char* getModeName ( int idx ) {
	return modes [ idx].name;
} 
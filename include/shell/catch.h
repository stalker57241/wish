#ifndef _SHELL_CATCH_H
#define _SHELL_CATCH_H

char* catchStdout ( int count, int* was_read );
char* catchStderr ( int count, int* was_read );
char* catchStdin ( int count, int* was_read );

#endif /* _SHELL_CATCH_H */
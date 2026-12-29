/*
 * The programs LoadProgram runs. Each one's main function returns the next
 * program in the low 16 bits and that program's argument above them.
 */
#ifndef PROGRAMS_H
#define PROGRAMS_H

enum {
    PROGRAM_FIELD,
    PROGRAM_BATTLE,
    PROGRAM_COPYLOGO,
    PROGRAM_TITLE,
    PROGRAM_MOVIE,
    PROGRAM_ENDING
};

#define NEXT_PROGRAM(program, argument) ((program) | ((argument) << 16))

#endif

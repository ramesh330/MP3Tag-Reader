#ifndef TYPES_H
#define TYPES_H

/*Alias for unsigned char*/
typedef unsigned char u8;

/*Status will be used in function for return */
typedef enum
{
    failure,
    success

}Status;

/* OperationType will be used in function for return*/
typedef enum
{
    view, 
    edit,
    help,
    unsupported

}OperationType;

#endif
#include <stdlib.h>
#include "queue.h"
#include "fatal.h"


#define MinQueueSize ( 5 )

struct QueueRecord{
    int Capacity;
    int Front;
    int Rear;
    ElementType *Array;
};


/* FUNCOES AUXILIARES */
/* numero de elementos na fila */
int size( Queue Q ){
    return ( Q->Rear - Q->Front + Q->Capacity ) % Q->Capacity;
}


/* indice do proximo elemento  */
int successor( int i, Queue Q ){
    return ( i + 1 ) % Q->Capacity;
}

/* FUNCOES DE MANIPULACAO DE QUEUES */
Queue CreateQueue( int MaxElements ){
    Queue Q;

    if( MaxElements < MinQueueSize )
        Error( "Queue size is too small" );

    Q = malloc( sizeof( struct QueueRecord ) );
    if( Q == NULL )
        FatalError( "Out of space!!!" );

    Q->Array = malloc( sizeof( ElementType ) * MaxElements );
    if( Q->Array == NULL )
        FatalError( "Out of space!!!" );

    Q->Capacity = MaxElements+1;
    MakeEmptyQueue( Q );

    return Q;
}


void DisposeQueue( Queue Q ){
    if( Q != NULL ){
        free( Q->Array );
        free( Q );
    }
}


int IsEmptyQueue( Queue Q ){
    return size( Q ) == 0;
}


int IsFullQueue( Queue Q ){
    return size( Q ) == Q->Capacity - 1;
}


void MakeEmptyQueue( Queue Q ){
    Q->Front = 0;
    Q->Rear = Q->Front;
}


void Enqueue(ElementType e, Queue Q){
    if (size( Q ) == Q->Capacity - 1)
        Error( "Error Overflow" );
    Q->Array[ Q->Rear ] = e;
    Q->Rear = successor( Q->Rear, Q );
}


ElementType Front( Queue Q ){
    if (IsEmptyQueue( Q ))
        Error( "Error: Empty queue" );
    return Q->Array[ Q->Front ];


ElementType Dequeue(ElementType x, Queue Q ){
    if (IsEmptyQueue( Q ))
        Error( "Error: Empty queue" );
    x = Q->Array[ Q->Front ];
    Q->Front = successor( Q->Front, Q );
    return x;
}

Queue inverte (Queue Q ){
    Queue Q2 = CreateQueue( size( Q ) );
    while ( !IsEmptyQueue( Q ) )
        Enqueue( Dequeue( Front( Q ), Q ), Q2 );
    return Q2;
}

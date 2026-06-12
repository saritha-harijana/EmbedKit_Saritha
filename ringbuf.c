#include<stdio.h>
#include<stdint.h>

#define BUFFER_SIZE 8
typedef struct
{
uint8_t data[BUFFER_SIZE];
uint8_t head;
uint8_t tail;
uint8_t count;
} RingBuffer;

void initBuffer(RingBuffer *rb)
{
rb->head = 0;
rb->tail = 0;
rb->count = 0;
}
int isFull(RingBuffer *rb)
{
return rb->count == BUFFER_SIZE;
}
int isEmpty(RingBuffer *rb)
{
return rb->count == 0;
}
int getCount(RingBuffer *rb)
{
return rb->count;
}
int writeData(RingBuffer *rb, uint8_t value)
{
if(isFull(rb))
{
return -1;
}
rb->data[rb->head] = value;
rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);
rb->count++;
return 0;
}
int readData(RingBuffer *rb, uint8_t *value)
{
if(isEmpty(rb))
{
return -1;
}
*value = rb->data[rb->tail];
rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);
rb->count--;
return 0;
}
int main()
{
RingBuffer rb;
uint8_t value;
initBuffer(&rb);
uint8_t firstData[8] = {0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48};
for(int i =0; i<8; i++)
{
if(writeData(&rb, firstData[i]) == 0)
{
printf("[WRITE] 0x%X -> OK (count=%d)\n",firstData[i],getCount(&rb));
}
}
if(writeData(&rb, 0x99) ==-1)
{
printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
}
for(int i =0; i<3; i++)
{
if(readData(&rb, &value) == 0)
{
printf("[READ] -> 0x%X (count=%d\n",value,getCount(&rb));
}
}
uint8_t secondData[3] = {0x49,0x4A,0x4B};
for(int i=0; i<3; i++)
{
if(writeData(&rb, secondData[i]) == 0)
{
printf("[WRITE] 0x%X -> OK (count=%d)\n",secondData[i],getCount(&rb));
}
}
while(!isEmpty(&rb))
{
readData(&rb,&value);
printf("[READ] -> 0x%X (count=%d)\n",value,getCount(&rb));
}
if(readData(&rb,&value) == -1)
{
printf("[READ] (empty) -> FAIL (buffer empty)\n");
}
return 0;
}



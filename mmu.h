#ifndef MMU_H 
#define MMU_H

int convert(int argc, char *argv[], char readIn[6], unsigned int logAddr);
int pageFault(int argc, char *argv[], int pageNum);
void initializeTimer();

extern bool tlbMiss;
extern int tlb[16][2];
extern double tlbHits;
extern int pageTable[];
extern int fifoIndex;
extern signed char *physMem;
extern double pageFaults;
extern int nextFrame;

#endif 

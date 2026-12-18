#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "mmu.h"

double pageFaults = 0;
double memRefs = 0;
int tlb[16][2]; // tlb[n][0] is pageNum and tlb[n][1] is frameNum
double tlbHits = 0;
bool tlbMiss;
int fifoIndex = 0;
int nextFrame = 0;
int pageTable[256];
signed char *physMem;

int main(int argc, char *argv[]) {
  int nof = atoi(argv[1]);
  physMem = malloc(nof * sizeof(char) * 256);
  initializeTimer(); // set values for frameLastUsed
  for (int i = 0; i < 16; i++){
    tlb[i][0] = -1;
    tlb[i][1] = -1;
  } 

  for (int i = 0; i < 256; i++){
    pageTable[i] = -1; // frame number
  }
  unsigned int physAddr;
  unsigned int logAddr;
  char readIn[8];
  char value;
  char outName[100];

  FILE *fptr; // file pointer
  fptr = fopen(argv[argc-1], "r"); // open file

  // const char* outName = "output256.csv";
  snprintf(outName, sizeof(outName), "output%d.csv", nof);
  FILE *outptr = fopen(outName, "w");

  while(fgets(readIn, 8, fptr)){ // read a line into readIn while there are lines
    readIn[strcspn(readIn, "\r\n")] = '\0';

      if (readIn[0] == '\0') {
        continue;
      }
    memRefs++;
    logAddr = atoi(readIn); // convert logical address to integer
    physAddr = convert(argc, argv, readIn, logAddr);

    // find data for value here
    value = physMem[((physAddr >> 8) & 0xFF) * 256 + (physAddr & 0xFF)];

    fprintf(outptr, "%u,%u,%d\n", logAddr, physAddr, (int) value);
  }
  fclose(fptr);

  double faultRate = (pageFaults / memRefs) * 100.0;
  double tlbHitRate = (tlbHits / memRefs) * 100.0;

  fprintf(outptr, "Page Faults Rate,%.2f%%,\n", faultRate);
  fprintf(outptr, "TLB Hits Rate,%.2f%%,", tlbHitRate);
  fclose(outptr);
  free(physMem);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "mmu.h"

int nof;
static int counter = 0;
static int frameLastUsed[256];
static int frameToPage[256];

void initializeTimer(){
  for (int i = 0; i < 256; i++) {
    frameLastUsed[i] = 0;
    frameToPage[i] = -1;
  }
}

int findLRU(){
  int lowestNum = frameLastUsed[0];
  int lruFrame = 0;
  for (int i = 0; i < nof; i++) {
    if (frameLastUsed[i] < lowestNum) {
      lowestNum = frameLastUsed[i];
      lruFrame = i;
    }
  }
  return lruFrame;
}

int convert(int argc, char *argv[], char readIn[6], unsigned int logAddr){
  nof = atoi(argv[1]);
  unsigned int frameNum;
  unsigned int pageNum;
  unsigned int offset;
  tlbMiss = true;
  counter++;

  // set logAddr to rightmost 16 bits with shifting and masking
  logAddr = logAddr & 0xFFFF;

  // give value to pageNum and offset
  pageNum = (logAddr >> 8) & 0xFF;
  offset = logAddr & 0xFF;

  //check tlb
  for (int i = 0; i < 16; i++){
    if (tlb[i][0] == pageNum){ // tlb hit
      frameNum = tlb[i][1];
      tlbHits++;
      tlbMiss = false;
      frameLastUsed[frameNum] = counter;
      break;
    }
  }

  // check page table
  if (tlbMiss){
    if (pageTable[pageNum] != -1){
      frameNum = pageTable[pageNum];
      frameLastUsed[frameNum] = counter;
    } else{
      frameNum = pageFault(argc-2, argv, pageNum);
      pageTable[pageNum] = frameNum; // update page table
    }
    // update TLB
    tlb[fifoIndex%16][0] = pageNum;
    tlb[fifoIndex%16][1] = frameNum;
    fifoIndex++;
  }
  return (frameNum << 8) + offset;
}

int pageFault(int argc, char *argv[], int pageNum){
  pageFaults++;
  int frameNum;
  if (nextFrame < nof) {
    frameNum = nextFrame++;
  } else{
    frameNum = findLRU(); // find frame to be deleted
    int victimPage = frameToPage[frameNum];
      if (victimPage != -1) { // set to invalid in page table if the victim page exists
        pageTable[victimPage] = -1;
      }
  }

  FILE *bsptr; // BACKING_STORE pointer
  char buffer[256];

  bsptr = fopen(argv[argc], "rb");
  fseek(bsptr, (long)pageNum * 256L, SEEK_SET);
  fread(buffer, 1, 256, bsptr);
  fclose(bsptr);
  memcpy(physMem + (frameNum * 256), buffer, 256); // store value from BACKING_STORE into page frame
  frameToPage[frameNum] = pageNum;
  frameLastUsed[frameNum] = counter;
  return frameNum;
}


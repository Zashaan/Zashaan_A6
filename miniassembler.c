/*--------------------------------------------------------------------*/
/* miniassembler.c                                                    */
/* Author: Bob Dondero, Donna Gabai                                   */
/*--------------------------------------------------------------------*/

#include "miniassembler.h"
#include <assert.h>
#include <stddef.h>

/*--------------------------------------------------------------------*/
/* Modify *puiDest in place,
   setting uiNumBits starting at uiDestStartBit (where 0 indicates
   the least significant bit) with bits taken from uiSrc,
   starting at uiSrcStartBit.
   uiSrcStartBit indicates the rightmost bit in the field.
   setField sets the appropriate bits in *puiDest to 1.
   setField never unsets any bits in *puiDest.                        */
static void setField(unsigned int uiSrc, unsigned int uiSrcStartBit,
                     unsigned int *puiDest, unsigned int uiDestStartBit,
                     unsigned int uiNumBits)
{
   /* creates the variables used to carry the function out */
   unsigned int uiStartBits;
   unsigned int uiExtracted;

   /* checks that puiDest is not null */
   assert(puiDest != NULL);

   /* creates the unsigned int with the correct number of bits */
   uiStartBits = (1U << uiNumBits) - 1U;

   /* extracts the correct bits needed */
   uiExtracted = (uiSrc >> uiSrcStartBit) & uiStartBits;

   /* shift to correct position and turn on only needed ones */
   *puiDest |= (uiExtracted << uiDestStartBit);
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_mov(unsigned int uiReg, int iImmed)
{
   unsigned int uiInstr;

   /* Base Instruction Code */
   uiInstr = 0x52800000;

   /* register to be inserted in instruction */
   setField(uiReg, 0, &uiInstr, 0, 5);

   /* put the iImmed into the instruction */
   setField((unsigned int)iImmed, 0, &uiInstr, 5, 16);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_adr(unsigned int uiReg, unsigned long ulAddr,
   unsigned long ulAddrOfThisInstr)
{
   unsigned int uiInstr;
   unsigned int uiDisp;
   long lDisp;

   /* Base Instruction Code */
   uiInstr = 0x10000000;

   /* register to be inserted in instruction */
   setField(uiReg, 0, &uiInstr, 0, 5);

   /* displacement to be split into immlo and immhi and inserted */
   lDisp = (long)(ulAddr - ulAddrOfThisInstr);
   uiDisp = (unsigned int) lDisp;

   setField(uiDisp, 0, &uiInstr, 29, 2);
   setField(uiDisp, 2, &uiInstr, 5, 19);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_strb(unsigned int uiFromReg,
   unsigned int uiToReg)
{
   unsigned int uiInstr;

   /* Base Instruction Code */
   uiInstr = 0x39000000;

   /* put the source register in the correct bits */
   setField(uiFromReg, 0, &uiInstr, 0, 5);

   /* put the destination register in the correct bits */
   setField(uiToReg, 0, &uiInstr, 5, 5);

   return uiInstr;
}

/*--------------------------------------------------------------------*/

unsigned int MiniAssembler_b(unsigned long ulAddr,
   unsigned long ulAddrOfThisInstr)
{
   unsigned int uiInstr;
   unsigned int uiDisp;
   long lDisp;

   /* Base Instruction Code */
   uiInstr = 0x14000000;

   /* calculate the displacement */
   lDisp = (long)((ulAddr - ulAddrOfThisInstr) / 4);
   uiDisp = (unsigned int) lDisp;

   /* put the displacement into the instructions */
   setField(uiDisp, 0, &uiInstr, 0, 26);

   return uiInstr;
}

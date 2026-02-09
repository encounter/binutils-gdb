/* PowerPC COFF support for BFD.
   Copyright (C) 2026 Free Software Foundation, Inc.

   This file is part of BFD, the Binary File Descriptor library.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software Foundation,
   Inc., 51 Franklin Street - Fifth Floor, Boston, MA 02110-1301, USA.  */

#ifndef COFF_POWERPC_H
#define COFF_POWERPC_H

#define COFFPOWERPC 1

#define L_LNNO_SIZE 2
#define INCLUDE_COMDAT_FIELDS_IN_AUXENT
#include "coff/external.h"

/* Big-endian PowerPC (Xbox 360).  */
#define PPCBEMAGIC	0x01f2

#undef  BADMAG
#define BADMAG(x) ((x).f_magic != PPCBEMAGIC)
#define POWERPC		1	/* Customize coffcode.h.  */

#define IMAGE_NT_OPTIONAL_HDR_MAGIC	0x10b

#define OMAGIC          0404    /* Object files, eg as output.  */
#define ZMAGIC          IMAGE_NT_OPTIONAL_HDR_MAGIC    /* Demand load format.  */
#define STMAGIC		0401	/* Target shlib.  */
#define SHMAGIC		0443	/* Host   shlib.  */

/* define some NT default values */
#define NT_SECTION_ALIGNMENT 0x1000
#define NT_FILE_ALIGNMENT    0x200
#define NT_DEF_RESERVE       0x100000
#define NT_DEF_COMMIT        0x1000

/* We use the .rdata section to hold read only data.  */
#define _LIT	".rdata"

/********************** RELOCATION DIRECTIVES **********************/
struct external_reloc
{
  char r_vaddr[4];
  char r_symndx[4];
  char r_type[2];
};

#define RELOC struct external_reloc
#define RELSZ 10

/* PowerPC relocation types.  */
#define IMAGE_REL_PPC_ABSOLUTE	0x0000	/* NOP.  */
#define IMAGE_REL_PPC_ADDR64	0x0001	/* 64-bit address.  */
#define IMAGE_REL_PPC_ADDR32	0x0002	/* 32-bit address.  */
#define IMAGE_REL_PPC_ADDR24	0x0003	/* 26-bit address, shifted left 2.  */
#define IMAGE_REL_PPC_ADDR16	0x0004	/* 16-bit address.  */
#define IMAGE_REL_PPC_ADDR14	0x0005	/* 16-bit address, shifted left 2.  */
#define IMAGE_REL_PPC_REL24	0x0006	/* 26-bit PC-relative, shifted left 2.  */
#define IMAGE_REL_PPC_REL14	0x0007	/* 16-bit PC-relative, shifted left 2.  */
#define IMAGE_REL_PPC_TOCREL16	0x0008	/* 16-bit offset from TOC base.  */
#define IMAGE_REL_PPC_TOCREL14	0x0009	/* 16-bit offset from TOC, shifted left 2.  */
#define IMAGE_REL_PPC_ADDR32NB	0x000A	/* 32-bit addr without image base.  */
#define IMAGE_REL_PPC_SECREL	0x000B	/* VA of containing section.  */
#define IMAGE_REL_PPC_SECTION	0x000C	/* Section header number.  */
#define IMAGE_REL_PPC_IFGLUE	0x000D	/* Substitute TOC restore insn.  */
#define IMAGE_REL_PPC_IMGLUE	0x000E	/* Symbol is glue code.  */
#define IMAGE_REL_PPC_SECREL16	0x000F	/* 16-bit section relative.  */
#define IMAGE_REL_PPC_REFHI	0x0010	/* High 16-bit reference.  */
#define IMAGE_REL_PPC_REFLO	0x0011	/* Low 16-bit reference.  */
#define IMAGE_REL_PPC_PAIR	0x0012	/* Paired relocation.  */
#define IMAGE_REL_PPC_SECRELLO	0x0013	/* Low 16-bit section relative.  */
#define IMAGE_REL_PPC_SECRELHI	0x0014	/* High 16-bit section relative.  */
#define IMAGE_REL_PPC_GPREL	0x0015	/* GP-relative.  */
#define IMAGE_REL_PPC_TOKEN	0x0016	/* CLR token.  */

/* Relocation type masks and flags.  */
#define IMAGE_REL_PPC_TYPEMASK	0x00FF
#define IMAGE_REL_PPC_NEG	0x0100
#define IMAGE_REL_PPC_BRTAKEN	0x0200
#define IMAGE_REL_PPC_BRNTAKEN	0x0400
#define IMAGE_REL_PPC_TOCDEFN	0x0800

#endif /* COFF_POWERPC_H */

/* BFD back-end for big-endian PowerPC COFF files (Xbox 360).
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
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#ifndef COFF_WITH_PE
#error non-PE COFF unsupported
#endif

#include "sysdep.h"
#include "bfd.h"
#include "libbfd.h"
#include "coff/powerpc.h"
#include "coff/internal.h"
#include "coff/pe.h"
#include "libcoff.h"
#include "libiberty.h"

#define coff_ppc_be_NULL NULL
#undef HOWTO_INSTALL_ADDEND
#define HOWTO_INSTALL_ADDEND 1
#define HOW(type, right, size, bits, pcrel, left, ovf, func, mask) \
  HOWTO (type, right, size, bits, pcrel, left, complain_overflow_##ovf, \
	 coff_ppc_be_##func, #type, true, mask, mask, false)

static const reloc_howto_type ppc_reloc_howto_abs
= HOW (IMAGE_REL_PPC_ABSOLUTE,
       0, 0, 0, false, 0, dont, NULL, 0);

static const reloc_howto_type ppc_reloc_howto_64
= HOW (IMAGE_REL_PPC_ADDR64,
       0, 8, 64, false, 0, dont, NULL, UINT64_C (-1));

static const reloc_howto_type ppc_reloc_howto_32
= HOW (IMAGE_REL_PPC_ADDR32,
       0, 4, 32, false, 0, signed, NULL, 0xffffffff);

static const reloc_howto_type ppc_reloc_howto_addr24
= HOW (IMAGE_REL_PPC_ADDR24,
       0, 4, 26, false, 0, signed, NULL, 0x3fffffc);

static const reloc_howto_type ppc_reloc_howto_16
= HOW (IMAGE_REL_PPC_ADDR16,
       0, 2, 16, false, 0, signed, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_addr14
= HOW (IMAGE_REL_PPC_ADDR14,
       0, 4, 16, false, 0, signed, NULL, 0xfffc);

static const reloc_howto_type ppc_reloc_howto_rel24
= HOW (IMAGE_REL_PPC_REL24,
       0, 4, 26, true, 0, signed, NULL, 0x3fffffc);

static const reloc_howto_type ppc_reloc_howto_rel14
= HOW (IMAGE_REL_PPC_REL14,
       0, 4, 16, true, 0, signed, NULL, 0xfffc);

static const reloc_howto_type ppc_reloc_howto_tocrel16
= HOW (IMAGE_REL_PPC_TOCREL16,
       0, 2, 16, false, 0, signed, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_tocrel14
= HOW (IMAGE_REL_PPC_TOCREL14,
       0, 4, 16, false, 0, signed, NULL, 0xfffc);

static const reloc_howto_type ppc_reloc_howto_32nb
= HOW (IMAGE_REL_PPC_ADDR32NB,
       0, 4, 32, false, 0, signed, NULL, 0xffffffff);

static const reloc_howto_type ppc_reloc_howto_secrel
= HOW (IMAGE_REL_PPC_SECREL,
       0, 4, 32, false, 0, dont, NULL, 0xffffffff);

static const reloc_howto_type ppc_reloc_howto_section
= HOW (IMAGE_REL_PPC_SECTION,
       0, 2, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_secrel16
= HOW (IMAGE_REL_PPC_SECREL16,
       0, 2, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_refhi
= HOW (IMAGE_REL_PPC_REFHI,
       16, 4, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_reflo
= HOW (IMAGE_REL_PPC_REFLO,
       0, 4, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_pair
= HOW (IMAGE_REL_PPC_PAIR,
       0, 4, 32, false, 0, dont, NULL, 0xffffffff);

static const reloc_howto_type ppc_reloc_howto_secrello
= HOW (IMAGE_REL_PPC_SECRELLO,
       0, 2, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_secrelhi
= HOW (IMAGE_REL_PPC_SECRELHI,
       16, 4, 16, false, 0, dont, NULL, 0xffff);

static const reloc_howto_type ppc_reloc_howto_gprel
= HOW (IMAGE_REL_PPC_GPREL,
       0, 2, 16, false, 0, signed, NULL, 0xffff);

static const reloc_howto_type* const ppc_howto_table[] = {
     &ppc_reloc_howto_abs,
     &ppc_reloc_howto_64,
     &ppc_reloc_howto_32,
     &ppc_reloc_howto_addr24,
     &ppc_reloc_howto_16,
     &ppc_reloc_howto_addr14,
     &ppc_reloc_howto_rel24,
     &ppc_reloc_howto_rel14,
     &ppc_reloc_howto_tocrel16,
     &ppc_reloc_howto_tocrel14,
     &ppc_reloc_howto_32nb,
     &ppc_reloc_howto_secrel,
     &ppc_reloc_howto_section,
     NULL,  /* IFGLUE - not used for objdump */
     NULL,  /* IMGLUE - not used for objdump */
     &ppc_reloc_howto_secrel16,
     &ppc_reloc_howto_refhi,
     &ppc_reloc_howto_reflo,
     &ppc_reloc_howto_pair,
     &ppc_reloc_howto_secrello,
     &ppc_reloc_howto_secrelhi,
     &ppc_reloc_howto_gprel,
};

/* No adjustment to addends should be needed.  The actual relocation
   addend is in the section contents.  */
#define CALC_ADDEND(abfd, ptr, reloc, cache_ptr)		\
  cache_ptr->addend = 0;

#ifndef NUM_ELEM
#define NUM_ELEM(a) ((sizeof (a)) / sizeof ((a)[0]))
#endif

#define NUM_RELOCS NUM_ELEM (ppc_howto_table)

#define coff_bfd_reloc_type_lookup		coff_ppc_be_reloc_type_lookup
#define coff_bfd_reloc_name_lookup		coff_ppc_be_reloc_name_lookup

static reloc_howto_type *
coff_ppc_be_reloc_type_lookup (bfd * abfd ATTRIBUTE_UNUSED,
			       bfd_reloc_code_real_type code)
{
  switch (code)
  {
  case BFD_RELOC_64:
    return &ppc_reloc_howto_64;
  case BFD_RELOC_32:
    return &ppc_reloc_howto_32;
  case BFD_RELOC_PPC_B26:
    return &ppc_reloc_howto_rel24;
  case BFD_RELOC_PPC_BA26:
    return &ppc_reloc_howto_addr24;
  case BFD_RELOC_PPC_B16:
    return &ppc_reloc_howto_rel14;
  case BFD_RELOC_PPC_BA16:
    return &ppc_reloc_howto_addr14;
  case BFD_RELOC_16:
    return &ppc_reloc_howto_16;
  case BFD_RELOC_HI16:
    return &ppc_reloc_howto_refhi;
  case BFD_RELOC_LO16:
    return &ppc_reloc_howto_reflo;
  case BFD_RELOC_RVA:
    return &ppc_reloc_howto_32nb;
  case BFD_RELOC_32_SECREL:
    return &ppc_reloc_howto_secrel;
  case BFD_RELOC_16_SECIDX:
    return &ppc_reloc_howto_section;
  default:
    BFD_FAIL ();
    return NULL;
  }

  return NULL;
}

static reloc_howto_type *
coff_ppc_be_reloc_name_lookup (bfd *abfd ATTRIBUTE_UNUSED,
			       const char *r_name)
{
  unsigned int i;

  for (i = 0; i < NUM_RELOCS; i++)
    if (ppc_howto_table[i] != NULL
	&& ppc_howto_table[i]->name != NULL
	&& strcasecmp (ppc_howto_table[i]->name, r_name) == 0)
      return ppc_howto_table[i];

  return NULL;
}

#define COFF_DEFAULT_SECTION_ALIGNMENT_POWER  2
#define COFF_PAGE_SIZE			      0x1000

static reloc_howto_type *
coff_ppc_be_rtype_lookup (unsigned int code)
{
  /* Mask off the flag bits to get the base type.  */
  unsigned int base = code & IMAGE_REL_PPC_TYPEMASK;

  if (base < NUM_RELOCS)
    return ppc_howto_table[base];
  return NULL;
}

#define RTYPE2HOWTO(cache_ptr, dst)					\
  ((cache_ptr)->howto = coff_ppc_be_rtype_lookup((dst)->r_type))

static reloc_howto_type *
coff_ppc_be_rtype_to_howto (bfd *abfd ATTRIBUTE_UNUSED,
			    asection *sec ATTRIBUTE_UNUSED,
			    struct internal_reloc *rel,
			    struct coff_link_hash_entry *h ATTRIBUTE_UNUSED,
			    struct internal_syment *sym ATTRIBUTE_UNUSED,
			    bfd_vma *addendp)
{
  reloc_howto_type *howto = coff_ppc_be_rtype_lookup (rel->r_type);

  /* Cancel out code in _bfd_coff_generic_relocate_section.  */
  *addendp = 0;

  return howto;
}

#define coff_rtype_to_howto coff_ppc_be_rtype_to_howto

#define SELECT_RELOC(x,howto) { (x).r_type = (howto)->type; }

#ifndef bfd_pe_print_pdata
#define bfd_pe_print_pdata      NULL
#endif

#ifdef COFF_WITH_PE
/* Return TRUE if this relocation should
   appear in the output .reloc section.  */

static bool
in_reloc_p (bfd * abfd ATTRIBUTE_UNUSED,
            reloc_howto_type * howto)
{
  return !howto->pc_relative;
}
#endif

#define coff_relocate_section _bfd_coff_generic_relocate_section

#include "coffcode.h"

/* Prevent assertion in md_apply_fix by forcing use_rela_p on for new
   sections.  */
static bool
coff_ppc_be_new_section_hook (bfd *abfd, asection *section)
{
  if (!coff_new_section_hook (abfd, section))
    return false;

  section->use_rela_p = 1;

  return true;
}

#define coff_ppc_be_close_and_cleanup coff_close_and_cleanup
#define coff_ppc_be_bfd_free_cached_info coff_bfd_free_cached_info
#define coff_ppc_be_get_section_contents coff_get_section_contents

/* Target vectors.  */
const bfd_target
#ifdef TARGET_SYM
  TARGET_SYM =
#else
# error "target symbol name not specified"
#endif
{
#ifdef TARGET_NAME
  TARGET_NAME,
#else
# error "target name not specified"
#endif
  bfd_target_coff_flavour,
  BFD_ENDIAN_BIG,		/* Data byte order is big.  */
  BFD_ENDIAN_LITTLE,		/* Header byte order is little.  */

  (HAS_RELOC | EXEC_P		/* Object flags.  */
   | HAS_LINENO | HAS_DEBUG
   | HAS_SYMS | HAS_LOCALS | WP_TEXT | D_PAGED | BFD_COMPRESS | BFD_DECOMPRESS),

  (SEC_HAS_CONTENTS | SEC_ALLOC | SEC_LOAD | SEC_RELOC /* Section flags.  */
#if defined(COFF_WITH_PE)
   | SEC_LINK_ONCE | SEC_LINK_DUPLICATES | SEC_READONLY | SEC_DEBUGGING
#endif
   | SEC_CODE | SEC_DATA | SEC_EXCLUDE ),

#ifdef TARGET_UNDERSCORE
  TARGET_UNDERSCORE,		/* Leading underscore.  */
#else
  0,				/* Leading underscore.  */
#endif
  '/',				/* Ar_pad_char.  */
  15,				/* Ar_max_namelen.  */
  0,				/* match priority.  */
  TARGET_KEEP_UNUSED_SECTION_SYMBOLS, /* keep unused section symbols.  */
  TARGET_MERGE_SECTIONS,

  /* Data conversion functions.  Big-endian data.  */
  bfd_getb64, bfd_getb_signed_64, bfd_putb64,
  bfd_getb32, bfd_getb_signed_32, bfd_putb32,
  bfd_getb16, bfd_getb_signed_16, bfd_putb16, /* Data.  */
  /* Header conversion functions.  Little-endian headers.  */
  bfd_getl64, bfd_getl_signed_64, bfd_putl64,
  bfd_getl32, bfd_getl_signed_32, bfd_putl32,
  bfd_getl16, bfd_getl_signed_16, bfd_putl16, /* Hdrs.  */

  /* Note that we allow an object file to be treated as a core file as well.  */
  {				/* bfd_check_format.  */
    _bfd_dummy_target,
    coff_object_p,
    bfd_generic_archive_p,
    coff_object_p
  },
  {				/* bfd_set_format.  */
    _bfd_bool_bfd_false_error,
    coff_mkobject,
    _bfd_generic_mkarchive,
    _bfd_bool_bfd_false_error
  },
  {				/* bfd_write_contents.  */
    _bfd_bool_bfd_false_error,
    coff_write_object_contents,
    _bfd_write_archive_contents,
    _bfd_bool_bfd_false_error
  },

  BFD_JUMP_TABLE_GENERIC (coff_ppc_be),
  BFD_JUMP_TABLE_COPY (coff),
  BFD_JUMP_TABLE_CORE (_bfd_nocore),
  BFD_JUMP_TABLE_ARCHIVE (_bfd_archive_coff),
  BFD_JUMP_TABLE_SYMBOLS (coff),
  BFD_JUMP_TABLE_RELOCS (coff),
  BFD_JUMP_TABLE_WRITE (coff),
  BFD_JUMP_TABLE_LINK (coff),
  BFD_JUMP_TABLE_DYNAMIC (_bfd_nodynamic),

  NULL,

  COFF_SWAP_TABLE
};

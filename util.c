/****************************************************************
 * file boehm-rps/util.c
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Description: This file is part of the Reflective Persistent System
 *      (Boehm variant) It contains several utility functions
 *
 * Author(s): Basile Starynkevitch, 92340 Bourg-la-Reine, France
 *      <basile@starynkevitch.net>
 *
 *      © Copyright (C) 2026 - 2027 Basile Starynkevitch
 *
 ****/
#include "boehmrps.h"

static const char _bprs_util_shortgit[] = BPRS_SHORTGIT;


static const char _bprs_b36_digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

extern void bprs_last_util (void);

const char *
bprs_shortgit_util (void)
{
  //assert ((char *) bprs_shortgit_util < (char *) bprs_last_util);
  return _bprs_util_shortgit;
}				/* end bprs_shortgit_util */

/// contributed by Bernard Schoenacker
bool
bprs_uint64_to_b36 (uint64_t val, char *out, int bufsiz)
{
  char tmp[16];
  size_t n = 0;

  if (out == NULL)
    return false;

  do
    {
      tmp[n++] = _bprs_b36_digits[val % 36];
      val /= 36;
    }
  while (val != 0);

  if (bufsiz < (int) n + 1)
    return false;

  for (int i = 0; i < (int) n; ++i)
    out[i] = tmp[n - 1 - i];

  out[n] = '\0';
  return true;
}				/* end bprs_uint64_to_b36 */

uint64_t
bprs_b36_to_uint64 (const char *s, const char **pend, bool *pok)
{
  unsigned long res = 0;
  char *end = NULL;
  if (!s)
    goto fail;
  res = strtoul (s, &end, 36);
  if (end && end > s)
    {
      if (pend)
	*pend = end;
      if (pok)
	*pok = true;
      return res;
    };
fail:
  if (pok)
    *pok = false;
  if (pend)
    *pend = s;
  return 0;
}				/* end bprs_b36_to_uint64_t */

Bprs_Int *
bprs_make_int (int64_t i)
{
  Bprs_Int *p = GC_MALLOC_ATOMIC (sizeof (Bprs_Int));
  p->i_kind = BprsKind_Int;
  p->i_gap = (intptr_t) p & BPRS_MASK_INT;
  p->i_magic = BPRS_INT_MAGIC;
  p->i_val = i;
  return p;
}				/* end bprs_make_int */






int64_t
bprs_get_int (const Bprs_Int *p, bool *pok)
{
  if (!p || p->i_kind != BprsKind_Int
      || p->i_magic != BPRS_INT_MAGIC
      || p->i_gap != ((intptr_t) p & BPRS_MASK_INT))
    {
      if (pok)
	*pok = false;
      return 0;
    };
  if (pok)
    *pok = true;
  return p->i_val;
}				/* end bprs_get_int */


const Bprs_Value *
bprs_boxed_int_as_value (const Bprs_Int *p)
{
  if (!p || p->i_kind != BprsKind_Int
      || p->i_magic != BPRS_INT_MAGIC
      || p->i_gap != ((intptr_t) p & BPRS_MASK_INT))
    return NULL;
  return (const Bprs_Value *) p;
}				/* end bprs_boxed_int_as_value */

const Bprs_Int *
bprs_value_to_boxed_int (const Bprs_Value *v)
{
  if (!v || v->v_kind != BprsKind_Int
      || v->v_magic != BPRS_INT_MAGIC
      || v->v_gap != ((intptr_t) v & BPRS_MASK_INT))
    return NULL;
  return (const Bprs_Int *) v;
}				/* end bprs_value_to_boxed_int */

uint32_t
bprs_hash_int (const Bprs_Int *p, bool *pok)
{
  if (!p || p->i_kind != BprsKind_Int
      || p->i_magic != BPRS_INT_MAGIC
      || p->i_gap != ((intptr_t) p & BPRS_MASK_INT))
    {
      if (pok)
	*pok = false;
      return 0;
    };
  if (pok)
    *pok = true;
  uint32_t h = (uint32_t) p->i_val;
  if (h == 0)
    h = ((p->i_val % 45233) & 0xfffff) + 2;
  assert (h != 0);
  return h;
}				/* end bprs_hash_int */


Bprs_Double *
bprs_make_double (double d)
{
  Bprs_Double *p = GC_MALLOC_ATOMIC (sizeof (Bprs_Double));
  p->d_kind = BprsKind_Double;
  p->d_gap = (intptr_t) p & BPRS_MASK_DOUBLE;
  p->d_magic = BPRS_DOUBLE_MAGIC;
  p->d_val = d;
  return p;
}				/* end bprs_make_double */

double
bprs_get_double (const Bprs_Double *p, bool *pok)
{
  if (!p || p->d_kind != BprsKind_Double
      || p->d_magic != BPRS_DOUBLE_MAGIC
      || p->d_gap != ((intptr_t) p & BPRS_MASK_DOUBLE))
    {
      if (pok)
	*pok = false;
      return __builtin_nan ("");
    };
  if (pok)
    *pok = true;
  return p->d_val;
}				/* end bprs_get_double */

uint32_t
bprs_hash_double (const Bprs_Double *p, bool *pok)
{
  uint32_t h = 0;
  if (!p || p->d_kind != BprsKind_Double
      || p->d_magic != BPRS_DOUBLE_MAGIC
      || p->d_gap != ((intptr_t) p & BPRS_MASK_DOUBLE))
    {
      if (pok)
	*pok = false;
      return 0;
    };
  if (pok)
    *pok = true;
  if (isnan (p->d_val))
    return 17;
  else if (isinf (p->d_val))
    return 45413;
  h = (uint32_t) round (log (fabs (p->d_val) + 0.0001) * 65.637);
  if (h == 0)
    h = 17;
  return h;
}				/* end bprs_hash_double */

const Bprs_Value *
bprs_boxed_double_as_value (const Bprs_Double *p)
{
  if (!p || p->d_kind != BprsKind_Double
      || p->d_magic != BPRS_DOUBLE_MAGIC
      || p->d_gap != ((intptr_t) p & BPRS_MASK_DOUBLE))
    return NULL;
  return (const Bprs_Value *) p;
}				/* end bprs_boxed_double_as_value */

const Bprs_Double *
bprs_value_to_boxed_double (const Bprs_Value *v)
{
  if (!v || v->v_kind != BprsKind_Double
      || v->v_magic != BPRS_DOUBLE_MAGIC
      || v->v_gap != ((intptr_t) v & BPRS_MASK_DOUBLE))
    return NULL;
  return (const Bprs_Double *) v;
}				/* end bprs_value_to_boxed_double */

uint32_t
bprs_hash_c_string (const char *s)
{
  if (!s || (uintptr_t) s < 0x100)
    return 0;
  unsigned h = 0;
  const uint8_t *us = (const uint8_t *) s;
  if (!s)
    return 0;
  unsigned bytlen = strlen (s);
  int cnt = 0;
  while (us)
    {
      ucs4_t uc = 0;
      int l = u8_mbtoucr (&uc, us, s + bytlen - (char *) us);
      if (l < 0)
	BPRS_FATAL ("corrupted UTF8 string %s", s);
      cnt++;
      us += l;
      if (cnt % 2 == 0)
	h = ((h * 443) ^ (uc * 347)) + (cnt & 0xff);
      else
	h = ((h * 311) ^ (uc * 359 + cnt % 17));
    };
  if (h == 0)
    h = bytlen + 1;
  return h;
}

Bprs_String *
bprs_make_string (const char *s)
{
  uint32_t bytlen = 0;
  uint32_t utflen = 0;
  if (!s || ((uintptr_t) s < 0X1000))
    return NULL;
  if (!s[0])
    return NULL;
  uint32_t hs = bprs_hash_c_string (s);
  if (!hs)
    return NULL;
  bytlen = strlen (s);
  utflen = u8_strlen ((uint8_t *) s);
  if (bytlen > INT_MAX / 4 || utflen > INT_MAX / 4)
    BPRS_FATAL ("too long string of %ud bytes and %ud UTF8 chars",
		bytlen, utflen);
  size_t alsiz = ((sizeof (Bprs_String) + bytlen + 2) | 0xf) + 1;
  Bprs_String *ps = GC_MALLOC_ATOMIC (alsiz);
  ps->s_kind = BprsKind_String;
  ps->s_gap = (intptr_t) ps & BPRS_MASK_STRING;
  ps->s_magic = BPRS_STRING_MAGIC;
  ps->s_hash = hs;
  ps->s_bytlen = bytlen;
  ps->s_utflen = utflen;
  strncpy (ps->s_val, s, bytlen);
  return ps;
}				/* end bprs_make_string */

const char *
bprs_get_string (const Bprs_String *ps, bool *pok)
{
  if (!ps || ((uintptr_t) ps < 0X1000)
      || ps->s_kind != BprsKind_String
      || ps->s_gap != ((intptr_t) ps & BPRS_MASK_STRING)
      || ps->s_magic != BPRS_STRING_MAGIC)
    {
      if (pok)
	*pok = false;
      return NULL;
    };
  assert (ps->s_hash == bprs_hash_c_string (ps->s_val));
  if (pok)
    *pok = true;
  return ps->s_val;
}				/* end bprs_get_string */

uint32_t
bprs_hash_string (const Bprs_String *ps, bool *pok)
{
  if (!ps || ((uintptr_t) ps < 0X1000)
      || ps->s_kind != BprsKind_String
      || ps->s_gap != ((intptr_t) ps & BPRS_MASK_STRING)
      || ps->s_magic != BPRS_STRING_MAGIC)
    {
      if (pok)
	*pok = false;
      return 0;
    };
  assert (ps->s_hash == bprs_hash_c_string (ps->s_val));
  if (pok)
    *pok = true;
  return ps->s_hash;
}				/* end bprs_hash_string */

uint32_t
bprs_byte_len_string (const Bprs_String *ps, bool *pok)
{
  if (!ps || ((uintptr_t) ps < 0X1000)
      || ps->s_kind != BprsKind_String
      || ps->s_gap != ((intptr_t) ps & BPRS_MASK_STRING)
      || ps->s_magic != BPRS_STRING_MAGIC)
    {
      if (pok)
	*pok = false;
      return 0;
    };
  if (pok)
    *pok = false;
  return ps->s_bytlen;
}				/* end bprs_byte_len_string */


uint32_t
bprs_utf_len_string (const Bprs_String *ps, bool *pok)
{
  if (!ps || ((uintptr_t) ps < 0X1000)
      || ps->s_kind != BprsKind_String
      || ps->s_gap != ((intptr_t) ps & BPRS_MASK_STRING)
      || ps->s_magic != BPRS_STRING_MAGIC)
    {
      if (pok)
	*pok = false;
      return 0;
    };
  if (pok)
    *pok = false;
  return ps->s_utflen;
}				/* end bprs_utf_len_string */


const Bprs_Value *
bprs_boxed_string_as_value (const Bprs_String *p)
{
  if (!p || p->s_kind != BprsKind_String
      || p->s_magic != BPRS_STRING_MAGIC
      || p->s_gap != ((intptr_t) p & BPRS_MASK_STRING))
    return NULL;
  return (const Bprs_Value *) p;
}				/* end bprs_boxed_string_as_value */

const Bprs_String *
bprs_value_to_boxed_string (const Bprs_Value *v)
{
  if (!v || v->v_kind != BprsKind_String
      || v->v_magic != BPRS_STRING_MAGIC
      || v->v_gap != ((intptr_t) v & BPRS_MASK_STRING))
    return NULL;
  return (const Bprs_String *) v;
}				/* end bprs_value_to_boxed_string */

void
bprs_warning_at (const char *srcfil, int lin, const char *fun,
		 const char *fmt, ...)
{
  va_list arg;
  fprintf (stderr, "%s:%d <%s> WARNING\n", srcfil, lin, fun);
  va_start (arg, fmt);
  vfprintf (stderr, fmt, arg);
  va_end (arg);
  fputc ('\n', stderr);
  fflush (stderr);
  fflush (NULL);		/* can be a GDB breakpoint */
}				/* end bprs_warning_at */

void
bprs_fatal_at (const char *srcfil, int lin, const char *fun,
	       const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);
  fprintf (stderr, "%s:%d <%s> FATAL\n", srcfil, lin, fun);
  vfprintf (stderr, fmt, args);
  va_end (args);
  fputc ('\n', stderr);
  fflush (stderr);
  va_end (args);
  fflush (NULL);		/* can be a GDB breakpoint */
  abort ();
}				/* end bprs_fatal_at */


struct bprs_sequence_st *
bprs_seq_gc_alloc (unsigned siz)
{
  struct bprs_sequence_st *seq = GC_MALLOC (sizeof (struct bprs_sequence_st));
  if (!seq)
    BPRS_FATAL ("failed to allocate bprs_sequence_st");
  memset ((void *) seq, 0, sizeof (struct bprs_sequence_st));
  bprs_seq_initialize (seq, siz);
  return seq;
}				/* end bprs_seq_gc_alloc */


void
bprs_seq_initialize (struct bprs_sequence_st *sq, unsigned siz)
{
  void *z = NULL;
  assert (sq);
  memset ((void *) sq, 0, sizeof (*sq));
  siz = (siz | 7) + 1;
  if (siz > UINT_MAX / 4)
    BPRS_FATAL ("too big siz %u for bprs_seq_initialize", siz);
  z = GC_MALLOC (siz * sizeof (void *));
  if (!z)
    BPRS_FATAL ("fail to GC_MALLOC %u words for bprs_seq_initialize", siz);
  *((uint16_t *) & sq->seq_magic) = BPRS_SEQ_MAGIC;
  sq->seq_typebits = 0;
  sq->seq_siz = siz;
  sq->seq_buf = (void **) z;
  sq->seq_len = 0;
}				/* end bprs_seq_initialize */

void
bprs_seq_append (struct bprs_sequence_st *sq, const void *ptr)
{
  if (!sq || sq->seq_magic != BPRS_SEQ_MAGIC)
    BPRS_FATAL ("invalid sq@%p in bprs_seq_append", sq);
  unsigned slen = sq->seq_len;
  unsigned sqsiz = sq->seq_siz;
  if (slen > sqsiz)
    BPRS_FATAL ("corrupted sq@%p in bprs_seq_append", sq);
  if (sqsiz > UINT_MAX / 3)
    BPRS_FATAL ("too big sq@%p (%u words) in bprs_seq_append", sq, sqsiz);
  if (slen + 2 > sqsiz)
    {
      unsigned newsiz = 1 + (((5 * slen / 4) + 10) | 7);
      assert (newsiz > sqsiz && newsiz < UINT_MAX / 2);
      void *newzon = GC_MALLOC (newsiz * sizeof (void *));
      if (!newzon)
	BPRS_FATAL ("out of memory (newsiz=%u) in bprs_seq_append", newsiz);
      memset (newzon, 0, newsiz * sizeof (void *));
      if (slen > 0)
	memcpy (newzon, (void *) sq->seq_buf, slen * sizeof (void *));
      sq->seq_buf = (void **) newzon;
      sq->seq_siz = newsiz;
    };
  Bprs_Kind ptrkind = bprs_value_kind (ptr);
  sq->seq_typebits |= (1 << (unsigned) ptrkind);
}				/* end bprs_seq_append */

int
bprs_seq_length (const struct bprs_sequence_st *sq)
{
  if (!sq || sq->seq_magic != BPRS_SEQ_MAGIC)
    return -1;
  unsigned slen = sq->seq_len;
  unsigned sqsiz = sq->seq_siz;
  if (slen > sqsiz)
    BPRS_FATAL ("corrupted sq@%p in bprs_seq_length", sq);
  return slen;
}

uint32_t
bprs_seq_bits_type (const struct bprs_sequence_st *sq)
{
  if (!sq || sq->seq_magic != BPRS_SEQ_MAGIC)
    return 0;
  return sq->seq_typebits;
}				/* end bprs_seq_bits_type */

void *
bprs_seq_nth (const struct bprs_sequence_st *sq, int rank)
{
  if (!sq || sq->seq_magic != BPRS_SEQ_MAGIC)
    return NULL;
  unsigned slen = sq->seq_len;
  unsigned sqsiz = sq->seq_siz;
  if (slen > sqsiz)
    BPRS_FATAL ("corrupted sq@%p in bprs_seq_nth", sq);
  if (rank < 0)
    rank += slen;
  assert (sq->seq_buf || sqsiz == 0);
  if (rank >= 0 && rank < (int) slen)
    return sq->seq_buf[rank];
  return NULL;
}				/* end bprs_seq_nth */

void
bprs_last_util (void)
{
}				/* end bprs_last_util */

/****************
 **                           for GNU Emacs...
 ** Local Variables: ;;
 ** compile-command: "make -j2" ;;
 ** End: ;;
 ****************/

/* end of file boehm-rps/util.c */

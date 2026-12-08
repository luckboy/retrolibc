/*
 * Copyright (c) 2026 Łukasz Szpakowski
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#ifndef _RETROLIBC_H
#define _RETROLIBC_H

#include <sys/types.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "priv_gmtime_r.h"

#ifndef PAGE_SIZE
#define PAGE_SIZE       (sysconf(_SC_PAGE_SIZE))
#endif

/* ctype.c */

int retrolibc_isalnum(int c);
int retrolibc_isalpha(int c);
int retrolibc_isascii(int c);
int retrolibc_iscntrl(int c);
int retrolibc_isdigit(int c);
int retrolibc_isgraph(int c);
int retrolibc_islower(int c);
int retrolibc_isprint(int c);
int retrolibc_ispunct(int c);
int retrolibc_isspace(int c);
int retrolibc_isupper(int c);
int retrolibc_isxdigit(int c);
int retrolibc_toascii(int c);
int retrolibc_tolower(int c);
int retrolibc_toupper(int c);

#ifdef RETROLIBC_CTYPE
#define isalnum retrolibc_isalnum
#define isalpha retrolibc_isalpha
#define isascii retrolibc_isascii
#define iscntrl retrolibc_iscntrl
#define isdigit retrolibc_isdigit
#define isgraph retrolibc_isgraph
#define islower retrolibc_islower
#define isprint retrolibc_isprint
#define ispunct retrolibc_ispunct
#define isspace retrolibc_isspace
#define isupper retrolibc_isupper
#define isxdigit retrolibc_isxdigit
#define toascii retrolibc_toascii
#define tolower retrolibc_tolower
#define toupper retrolibc_toupper
#endif

/* glob.c */

#define RETROLIBC_GLOB_APPEND   (1 << 0)
#define RETROLIBC_GLOB_DOOFFS   (1 << 1)
#define RETROLIBC_GLOB_ERR      (1 << 2)
#define RETROLIBC_GLOB_MARK     (1 << 3)
#define RETROLIBC_GLOB_NOCHECK  (1 << 4)
#define RETROLIBC_GLOB_NOESCAPE (1 << 5)
#define RETROLIBC_GLOB_NOSORT   (1 << 6)

#define RETROLIBC_GLOB_ABORTED  1
#define RETROLIBC_GLOB_NOMATCH  2
#define RETROLIBC_GLOB_NOSPACE  3
#define RETROLIBC_GLOB_NOSYS    4

typedef struct
{
  size_t gl_pathc;
  char **gl_pathv;
  size_t gl_offs;
  size_t __gl_pathv_capacity;
} retrolibc_glob_t;

int retrolibc_glob(const char *pattern, int flags, int(*errfun)(const char *, int), retrolibc_glob_t *glob);
void retrolibc_globfree(retrolibc_glob_t *glob);

#ifdef RETROLIBC_GLOB

#define GLOB_APPEND     RETROLIBC_GLOB_APPEND
#define GLOB_DOOFFS     RETROLIBC_GLOB_DOOFFS
#define GLOB_ERR        RETROLIBC_GLOB_ERR
#define GLOB_MARK       RETROLIBC_GLOB_MARK
#define GLOB_NOCHECK    RETROLIBC_GLOB_NOCHECK
#define GLOB_NOESCAPE   RETROLIBC_GLOB_NOESCAPE
#define GLOB_NOSORT     RETROLIBC_GLOB_NOSORT

#define GLOB_ABORTED    RETROLIBC_GLOB_ABORTED
#define GLOB_NOMATCH    RETROLIBC_GLOB_NOMATCH
#define GLOB_NOSPACE    RETROLIBC_GLOB_NOSPACE
#define GLOB_NOSYS      RETROLIBC_GLOB_NOSYS

#define glob_t retrolibc_glob_t
#define glob retrolibc_glob
#define globfree retrolibc_globfree

#endif

/* regex.c */

#define RETROLIBC_REG_EXTENDED  (1 << 0)
#define RETROLIBC_REG_ICASE     (1 << 1)
#define RETROLIBC_REG_NOSUB     (1 << 2)
#define RETROLIBC_REG_NEWLINE   (1 << 3)

#define RETROLIBC_REG_NOTBOL    (1 << 0)
#define RETROLIBC_REG_NOTEOL    (1 << 1)

#define RETROLIBC_REG_NOMATCH   1
#define RETROLIBC_REG_BADPAT    2
#define RETROLIBC_REG_ECOLLATE  3
#define RETROLIBC_REG_ECTYPE    4
#define RETROLIBC_REG_EESCAPE   5
#define RETROLIBC_REG_ESUBREG   6
#define RETROLIBC_REG_EBRACK    7
#define RETROLIBC_REG_EPAREN    8
#define RETROLIBC_REG_EBRACE    9
#define RETROLIBC_REG_BADBR     10
#define RETROLIBC_REG_ERANGE    11
#define RETROLIBC_REG_ESPACE    12
#define RETROLIBC_REG_BADRPT    13
#define RETROLIBC_REG_ENOSYS    14

typedef struct
{
  unsigned char *__bytecode;
  size_t re_nsub;
  int __cflags;
} retrolibc_regex_t;

typedef ssize_t retrolibc_regoff_t;

typedef struct
{
  retrolibc_regoff_t re_so;
  retrolibc_regoff_t re_eo;
} retrolibc_regmatch_t;

int retrolibc_regcomp(retrolibc_regex_t *reg, const char *pattern, int cflags);
int retrolibc_regexec(const retrolibc_regex_t *reg, const char *s, size_t nmatches, retrolibc_regmatch_t matches[], int eflags);
size_t retrolibc_regerror(int errcode, const retrolibc_regex_t *reg, char *errbuf, size_t errbuf_size);
void retrolibc_regfree(retrolibc_regex_t *reg);

#ifdef RETROLIBC_REGEX

#define REG_EXTENDED    RETROLIBC_REG_EXTENDED
#define REG_ICASE       RETROLIBC_REG_ICASE
#define REG_NOSUB       RETROLIBC_REG_NOSUB
#define REG_NEWLINE     RETROLIBC_REG_NEWLINE

#define REG_NOTBOL      RETROLIBC_REG_NOTBOL
#define REG_NOTEOL      RETROLIBC_REG_NOTEOL

#define REG_NOMATCH     RETROLIBC_REG_NOMATCH
#define REG_BADPAT      RETROLIBC_REG_BADPAT
#define REG_ECOLLATE    RETROLIBC_REG_ECOLLATE
#define REG_ECTYPE      RETROLIBC_REG_ECTYPE
#define REG_EESCAPE     RETROLIBC_REG_EESCAPE
#define REG_ESUBREG     RETROLIBC_REG_ESUBREG
#define REG_EBRACK      RETROLIBC_REG_EBRACK
#define REG_EPAREN      RETROLIBC_REG_EPAREN
#define REG_EBRACE      RETROLIBC_REG_EBRACE
#define REG_BADBR       RETROLIBC_REG_BADBR
#define REG_ERANGE      RETROLIBC_REG_ERANGE
#define REG_ESPACE      RETROLIBC_REG_ESPACE
#define REG_BADRPT      RETROLIBC_REG_BADRPT
#define REG_ENOSYS      RETROLIBC_REG_ENOSYS

#define regex_t retrolibc_regex_t
#define regoff_t retrolibc_regoff_t
#define regmatch_t retrolibc_regmatch_t

#define regcomp retrolibc_regcomp
#define regexec retrolibc_regexec
#define regerror retrolibc_regerror
#define regfree retrolibc_regfree

#endif

/* stdio.c */

typedef struct
{
  off_t __offset;
} retrolibc_fpos_t;

extern FILE *mock_stdin;
extern FILE *mock_stdout;
extern FILE *mock_stderr;

int retrolibc_fgetc(FILE *f);
int retrolibc_fgetpos(FILE *f, retrolibc_fpos_t *pos);
char *retrolibc_fgets(char *s, int n, FILE *f);
int retrolibc_fputc(int c, FILE *f);
int retrolibc_fputs(const char *s, FILE *f);
long retrolibc_ftell(FILE *f);
int retrolibc_fseek(FILE *f, long offset, int whence);
int retrolibc_fsetpos(FILE *f, const retrolibc_fpos_t *pos);
int retrolibc_getc(FILE *f);
int retrolibc_getchar(void);
int retrolibc_getchar_unlocked(void);
char *retrolibc_gets(char *s);
int retrolibc_getw(FILE *f);
void retrolibc_perror(const char *s);
int retrolibc_printf(const char *format, ...);
int retrolibc_putc(int c, FILE *f);
int retrolibc_putchar(int c);
int retrolibc_putchar_unlocked(int c);
int retrolibc_puts(const char *s);
int retrolibc_putw(int w, FILE *f);
void retrolibc_rewind(FILE *f);
int retrolibc_scanf(const char *format, ...);
void retrolibc_setbuf(FILE *f, char *buf);
int retrolibc_vprintf(const char *format, va_list ap);
int retrolibc_vscanf(const char *format, va_list ap);

#ifdef RETROLIBC_STDIO

#define fpos_t retrolibc_fpos_t

#undef stdin
#undef stdout
#undef stderr
#define stdin mock_stdin
#define stdout mock_stdout
#define stderr mock_stderr

#define fgetc retrolibc_fgetc
#define fgetpos retrolibc_fgetpos
#define fgets retrolibc_fgets
#define fputc retrolibc_fputc
#define fputs retrolibc_fputs
#define ftell retrolibc_ftell
#define fseek retrolibc_fseek
#define fsetpos retrolibc_fsetpos
#define getc retrolibc_getc
#define getchar retrolibc_getchar
#define getchar_unlocked retrolibc_getchar_unlocked
#define gets retrolibc_gets
#define getw retrolibc_getw
#define perror retrolibc_perror
#define printf retrolibc_printf
#define putc retrolibc_putc
#define putchar retrolibc_putchar
#define putchar_unlocked retrolibc_putchar_unlocked
#define puts retrolibc_puts
#define putw retrolibc_putw
#define rewind retrolibc_rewind
#define scanf retrolibc_scanf
#define setbuf retrolibc_setbuf
#define vprintf retrolibc_vprintf
#define vscanf retrolibc_vscanf

#endif

/* stdlib.c */

typedef struct
{
  int quot;
  int rem;
} retrolibc_div_t;

typedef struct
{
  long quot;
  long rem;
} retrolibc_ldiv_t;

typedef struct
{
  long long quot;
  long long rem;
} retrolibc_lldiv_t;

long retrolibc_a64l(const char *s);
int retrolibc_abs(int x);
double retrolibc_atof(const char *s);
int retrolibc_atoi(const char *s);
long retrolibc_atol(const char *s);
long long retrolibc_atoll(const char *s);
void *retrolibc_calloc(size_t n, size_t size);
retrolibc_div_t retrolibc_div(int n, int d);
char *retrolibc_ecvt(double n, int ndigits, int *decpt, int *sign);
char *retrolibc_fcvt(double n, int ndigits, int *decpt, int *sign);
char *retrolibc_gcvt(double n, int ndigits, char *buf);
char *retrolibc_getenv(const char *name);
int retrolibc_getsubopt(char **opt, char * const *tokens, char **value);
char *retrolibc_l64a(long n);
long retrolibc_labs(long x);
retrolibc_ldiv_t retrolibc_ldiv(long n, long d);
long long retrolibc_llabs(long long x);
retrolibc_lldiv_t retrolibc_lldiv(long long n, long long d);
int retrolibc_putenv(const char *s);
int retrolibc_rand_r(unsigned *seed);

#ifdef RETROLIBC_STDLIB

#define environ retrolibc_environ

#define div_t retrolibc_div_t
#define ldiv_t retrolibc_ldiv_t
#define lldiv_t retrolibc_lldiv_t

#define a64l retrolibc_a64l
#define abs retrolibc_abs
#define atof retrolibc_atof
#define atoi retrolibc_atoi
#define atol retrolibc_atol
#define atoll retrolibc_atoll
#define calloc retrolibc_calloc
#define div retrolibc_div
#define ecvt retrolibc_ecvt
#define fcvt retrolibc_fcvt
#define gcvt retrolibc_gcvt
#define getenv retrolibc_getenv
#define getsubopt retrolibc_getsubopt
#define l64a retrolibc_l64a
#define labs retrolibc_labs
#define ldiv retrolibc_ldiv
#define llabs retrolibc_llabs
#define lldiv retrolibc_lldiv
#define putenv retrolibc_putenv
#define rand_r retrolibc_rand_r
#define __efcvt retrolibc___efcvt

#endif

/* string.c */

void *retrolibc_memccpy(void *d, const void *s, int c, size_t n);
void *retrolibc_memchr(const void *s, int c, size_t n);
int retrolibc_memcmp(const void *s, const void *s2, size_t n);
void *retrolibc_memcpy(void *d, const void *s, size_t n);
void *retrolibc_memmove(void *d, const void *s, size_t n);
void *retrolibc_memset(void *d, int c, size_t n);
char *retrolibc_strcat(char *d, const char *s);
char *retrolibc_strchr(const char *s, int c);
int retrolibc_strcmp(const char *s, const char *s2);
int retrolibc_strcoll(const char *s, const char *s2);
char *retrolibc_strcpy(char *d, const char *s);
size_t retrolibc_strcspn(const char *s, const char *r);
char *retrolibc_strdup(const char *s);
size_t retrolibc_strlen(const char *s);
char *retrolibc_strncat(char *d, const char *s, size_t n);
int retrolibc_strncmp(const char *s, const char *s2, size_t n);
char *retrolibc_strncpy(char *d, const char *s, size_t n);
char *retrolibc_strpbrk(const char *s, const char *a);
char *retrolibc_strrchr(const char *s, int c);
size_t retrolibc_strspn(const char *s, const char *a);
char *retrolibc_strstr(const char *s, const char *s2);
char *retrolibc_strtok(char *s, const char *sep);
char *retrolibc_strtok_r(char *s, const char *sep, char **lasts);
size_t retrolibc_strxfrm(char *d, const char *s2, size_t n);

#ifdef RETROLIBC_STRING
#define memccpy retrolibc_memccpy
#define memccpy retrolibc_memccpy
#define memchr retrolibc_memchr
#define memcmp retrolibc_memcmp
#define memcpy retrolibc_memcpy
#define memmove retrolibc_memmove
#define memset retrolibc_memset
#define strcat retrolibc_strcat
#define strchr retrolibc_strchr
#define strcmp retrolibc_strcmp
#define strcoll retrolibc_strcoll
#define strcpy retrolibc_strcpy
#define strcspn retrolibc_strcspn
#define strdup retrolibc_strdup
#define strlen retrolibc_strlen
#define strncat retrolibc_strncat
#define strncmp retrolibc_strncmp
#define strncpy retrolibc_strncpy
#define strpbrk retrolibc_strpbrk
#define strrchr retrolibc_strrchr
#define strspn retrolibc_strspn
#define strstr retrolibc_strstr
#define strtok retrolibc_strtok
#define strtok_r retrolibc_strtok_r
#define strxfrm retrolibc_strxfrm
#endif

/* strings.c */

int retrolibc_bcmp(const void *s, const void *s2, size_t n);
void retrolibc_bcopy(const void *s, void *d, size_t n);
void retrolibc_bzero(void *d, size_t n);
int retrolibc_ffs(int i);
char *retrolibc_index(const char *s, int c);
char *retrolibc_rindex(const char *s, int c);
int retrolibc_strcasecmp(const char *s, const char *s2);
int retrolibc_strncasecmp(const char *s, const char *s2, size_t n);

#ifdef RETROLIBC_STRINGS
#define bcmp retrolibc_bcmp
#define bcopy retrolibc_bcopy
#define bzero retrolibc_bzero
#define ffs retrolibc_ffs
#define index retrolibc_index
#define rindex retrolibc_rindex
#define strcasecmp retrolibc_strcasecmp
#define strncasecmp retrolibc_strncasecmp
#endif

/* time.c */

struct retrolibc_tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long tm_gmtoff;
  const char *tm_zone;
};

char *retrolibc_asctime(const struct retrolibc_tm *retrolibc_tm);
char *retrolibc_asctime_r(const struct retrolibc_tm *retrolibc_tm, char *buf);
char *retrolibc_ctime(const time_t *time);
char *retrolibc_ctime_r(const time_t *time, char *buf);
double retrolibc_difftime(time_t time1, time_t time0);
struct retrolibc_tm *retrolibc_gmtime(const time_t *time);
struct retrolibc_tm *retrolibc_localtime(const time_t *time);

#ifdef RETROLIBC_TIME
#define asctime retrolibc_asctime
#define asctime_r retrolibc_asctime_r
#define ctime retrolibc_ctime
#define ctime_r retrolibc_ctime_r
#define difftime retrolibc_difftime
#define gmtime retrolibc_gmtime
#define localtime retrolibc_localtime
#endif

/* bsearch.c */

void *retrolibc_bsearch(const void *key, const void *base, size_t n, size_t width, int (*cmp)(const void *, const void *));

#ifdef RETROLIBC_BSEARCH
#define bsearch retrolibc_bsearch
#endif

/* efcvt.c */

char *retrolibc___efcvt(double n, int ndigits, int *decpt, int *sign, char *buf, int max_ndigits, int is_ecvt);

#ifdef RETROLIBC_EFCVT
#define __efcvt retrolibc___efcvt
#endif

/* file.c */

#define RETROLIBC_BUFSIZ        2048

#define RETROLIBC__IOFBF        0
#define RETROLIBC__IOLBF        1
#define RETROLIBC__IONBF        2

#define RETROLIBC_EOF           (-1)

struct retrolibc___FILE;

typedef struct retrolibc___FILE retrolibc_FILE;

extern retrolibc_FILE *retrolibc_stdin;
extern retrolibc_FILE *retrolibc_stdout;
extern retrolibc_FILE *retrolibc_stderr;

extern pthread_mutex_t retrolibc___file_list_mutex;
extern struct retrolibc___FILE *retrolibc___first_file;
extern struct retrolibc___FILE *retrolibc___last_file;

void retrolibc___add_file(struct retrolibc___FILE *f);
void retrolibc___remove_file(struct retrolibc___FILE *f);

int retrolibc___fdclose_unlocked(struct retrolibc___FILE *f);
int retrolibc___fflush_unlocked(struct retrolibc___FILE *f, int flags);
int retrolibc___mode_to_oflags(const char *s);
int retrolibc___init_file(struct retrolibc___FILE *f);

void retrolibc___init_stdio(void);

void retrolibc_clearerr(retrolibc_FILE *f);
int retrolibc_fclose(retrolibc_FILE *f);
retrolibc_FILE *retrolibc_fdopen(int fd, const char *mode);
int retrolibc_feof(retrolibc_FILE *f);
int retrolibc_ferror(retrolibc_FILE *f);
int retrolibc_fflush(retrolibc_FILE *f);
int retrolibc_fileno(retrolibc_FILE *);
void retrolibc_flockfile(retrolibc_FILE *f);
retrolibc_FILE *retrolibc_fopen(const char *filename, const char *mode);
size_t retrolibc_fread(void *buf, size_t size, size_t n, retrolibc_FILE *f);
retrolibc_FILE *retrolibc_freopen(retrolibc_FILE *f, const char *filename, const char *mode);
int retrolibc_fseeko(retrolibc_FILE *f, off_t offset, int whence);
off_t retrolibc_ftello(retrolibc_FILE *f);
int retrolibc_ftrylockfile(retrolibc_FILE *f);
void retrolibc_funlockfile(retrolibc_FILE *f);
size_t retrolibc_fwrite(const void *buf, size_t size, size_t n, retrolibc_FILE *f);
int retrolibc_getc_unlocked(retrolibc_FILE *f);
int retrolibc_pclose(retrolibc_FILE *f);
retrolibc_FILE *retrolibc_popen(const char *command, const char *mode);
int retrolibc_putc_unlocked(int c, retrolibc_FILE *f);
int retrolibc_setvbuf(retrolibc_FILE *f, char *buf, int type, size_t size);
int retrolibc_ungetc(int c, retrolibc_FILE *f);

#ifdef RETROLIBC_FILE

#undef BUFSIZ
#define BUFSIZ          RETROLIBC_BUFSIZ

#undef _IOFBF
#undef _IOLBF
#undef _IONBF
#define _IOFBF          RETROLIBC__IOFBF
#define _IOLBF          RETROLIBC__IOLBF
#define _IONBF          RETROLIBC__IONBF

#undef EOF
#define EOF             RETROLIBC_EOF

#define FILE retrolibc_FILE

#undef stdin
#undef stdout
#undef stderr
#define stdin retrolibc_stdin
#define stdout retrolibc_stdout
#define stderr retrolibc_stderr

#define __file_list_mutex retrolibc___file_list_mutex
#define __first_file retrolibc___first_file
#define __last_file retrolibc___last_file

#define __add_file retrolibc___add_file
#define __remove_file retrolibc___remove_file

#define __fflush_unlocked retrolibc___fflush_unlocked
#define __fdclose_unlocked retrolibc___fdclose_unlocked
#define __mode_to_oflags retrolibc___mode_to_oflags
#define __init_file retrolibc___init_file

#define __init_stdio retrolibc___init_stdio

#define clearerr retrolibc_clearerr
#define fclose retrolibc_fclose
#define fdopen retrolibc_fdopen
#define feof retrolibc_feof
#define ferror retrolibc_ferror
#define fflush retrolibc_fflush
#define fileno retrolibc_fileno
#define flockfile retrolibc_flockfile
#define fopen retrolibc_fopen
#define fread retrolibc_fread
#define freopen retrolibc_freopen
#define fseeko retrolibc_fseeko
#define ftello retrolibc_ftello
#define ftrylockfile retrolibc_ftrylockfile
#define funlockfile retrolibc_funlockfile
#define fwrite retrolibc_fwrite
#define getc_unlocked retrolibc_getc_unlocked
#define pclose retrolibc_pclose
#define popen retrolibc_popen
#define putc_unlocked retrolibc_putc_unlocked
#define setvbuf retrolibc_setvbuf
#define ungetc retrolibc_ungetc

#define fread_unlocked retrolibc_fread_unlocked
#define fwrite_unlocked retrolibc_fwrite_unlocked

#endif

/* fnmatch.c */

int retrolibc_fnmatch(const char *pattern, const char *s, int flags);

#ifdef RETROLIBC_FNMATCH
#define fnmatch retrolibc_fnmatch
#endif

/* fprintf.c */

int retrolibc_fprintf(FILE *f, const char *format, ...);
int retrolibc_snprintf(char *s, size_t n, const char *format, ...);
int retrolibc_sprintf(char *s, const char *format, ...);
int retrolibc_vfprintf(FILE *f, const char *format, va_list ap);
int retrolibc_vsnprintf(char *s, size_t n, const char *format, va_list ap);
int retrolibc_vsprintf(char *s, const char *format, va_list ap);

#ifdef RETROLIBC_FPRINTF

#define fprintf retrolibc_fprintf
#define snprintf retrolibc_snprintf
#define sprintf retrolibc_sprintf
#define vfprintf retrolibc_vfprintf
#define vsnprintf retrolibc_vsnprintf
#define vsprintf retrolibc_vsprintf

#define __efcvt retrolibc___efcvt
#define __ulltostr retrolibc___ulltostr

#endif

/* fscanf.c */

int retrolibc_fscanf(FILE *f, const char *format, ...);
int retrolibc_sscanf(const char *s, const char *format, ...);
int retrolibc_vfscanf(FILE *f, const char *format, va_list ap);
int retrolibc_vsscanf(const char *s, const char *format, va_list ap);

#ifdef RETROLIBC_FSCANF
#define fscanf retrolibc_fscanf
#define sscanf retrolibc_sscanf
#define vfscanf retrolibc_vfscanf
#define vsscanf retrolibc_vsscanf
#endif

/* getdate.c */

extern int retrolibc_getdate_err;
struct tm *retrolibc_getdate(const char *s);

#ifdef RETROLIBC_GETDATE
#define getdate_err retrolibc_getdate_err
#define getdate retrolibc_getdate
#endif

/* getopt.c */

extern char *retrolibc_optarg;
extern int retrolibc_optind;
extern int retrolibc_opterr;
extern int retrolibc_optopt;
int retrolibc_getopt(int argc, char * const argv[], const char *opts);

#ifdef RETROLIBC_GETOPT
#define optarg retrolibc_optarg
#define optind retrolibc_optind
#define opterr retrolibc_opterr
#define optopt retrolibc_optopt
#define getopt retrolibc_getopt
#endif

/* glob_fnmatch.c */

#define RETROLIBC_FNM_NOMATCH   1
#define RETROLIBC_FNM_NOSYS     2

#define RETROLIBC_FNM_PATHNAME  (1 << 0)
#define RETROLIBC_FNM_PERIOD    (1 << 1)
#define RETROLIBC_FNM_NOESCAPE  (1 << 2)

const char *retrolibc___glob_fnmatch(const char *pattern, const char *s, int flags, int is_first_char);

#if defined(RETROLIBC_GLOB_FNMATCH) || defined(RETROLIBC_FNMATCH) || defined(RETROLIBC_GLOB)

#define FNM_NOMATCH     RETROLIBC_FNM_NOMATCH
#define FNM_NOSYS       RETROLIBC_FNM_NOSYS

#define FNM_PATHNAME    RETROLIBC_FNM_PATHNAME
#define FNM_PERIOD      RETROLIBC_FNM_PERIOD
#define FNM_NOESCAPE    RETROLIBC_FNM_NOESCAPE

#define __glob_fnmatch retrolibc___glob_fnmatch

#endif

/* gmtime_r.c */

struct retrolibc_tm *retrolibc_gmtime_r(const time_t *time, struct retrolibc_tm *retrolibc_tm);
int retrolibc___cmp_tm_with_tz_rule(const struct retrolibc_tm *retrolibc_tm, const struct tz_rule *rule);
time_t retrolibc___mktime_no_tzset(const struct retrolibc_tm *retrolibc_tm);

#if defined(RETROLIBC_GMTIME_R) || defined(RETROLIBC_LOCALTIME_R) || defined(RETROLIBC_TIME)
#define tm retrolibc_tm
#define gmtime_r retrolibc_gmtime_r
#define __cmp_tm_with_tz_rule retrolibc___cmp_tm_with_tz_rule
#define __mktime_no_tzset retrolibc___mktime_no_tzset
#endif

/* localtime_r.c */

struct tm *retrolibc_localtime_r(const time_t *time, struct retrolibc_tm *retrolibc_tm);
time_t retrolibc_mktime(struct retrolibc_tm *retrolibc_tm);

#if defined(RETROLIBC_LOCALTIME_R) || defined(RETROLIBC_TIME)
#define localtime_r retrolibc_localtime_r
#define mktime retrolibc_mktime
#endif

/* malloc.c */

int mock_brk(void *addr);
void *mock_sbrk(intptr_t inc);

void *retrolibc_malloc(size_t size);
void *retrolibc_realloc(void *p, size_t size);
void retrolibc_free(void *p);

#ifdef RETROLIBC_MALLOC

#define brk mock_brk
#define sbrk mock_sbrk

#define malloc retrolibc_malloc
#define realloc retrolibc_realloc
#define free retrolibc_free

#endif

/* month_names.c */

#if defined(RETROLIBC_MONTH_NAMES) || defined(RETROLIBC_STRFTIME) || defined(RETROLIBC_STRPTIME) || defined(RETROLIBC_TIME)
#define __month_names retrolibc___month_names
#define __abbreviated_month_names retrolibc___abbreviated_month_names
#endif

/* nosys_getcwd.c */

char *retrolibc___nosys_getcwd(char *buf, size_t size);

#ifdef RETROLIBC_NOSYS_GETCWD
#define __nosys_getcwd retrolibc___nosys_getcwd
#endif

/* qsort.c */

void retrolibc_qsort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *));

#ifdef RETROLIBC_QSORT
#define qsort retrolibc_qsort
#endif

/* strerror.c */

extern int retrolibc_sys_nerr;
extern const char *retrolibc_sys_errlist[];

char *retrolibc_strerror(int errnum);

#ifdef RETROLIBC_STRERROR

#define sys_nerr retrolibc_sys_nerr
#define sys_errlist retrolibc_sys_errlist

#define strerror retrolibc_strerror

#endif

/* strftime.c */

size_t retrolibc_strftime(char *s, size_t maxsize, const char *format, const struct retrolibc_tm *retrolibc_tm);

#ifdef RETROLIBC_STRFTIME
#define tm retrolibc_tm
#define strftime retrolibc_strftime
#define mktime retrolibc_mktime
#define __ulltostr retrolibc___ulltostr
#endif

/* strptime.c */

char *retrolibc_strptime(const char *buf, const char *format, struct retrolibc_tm *retrolibc_tm);

#ifdef RETROLIBC_STRPTIME
#define tm retrolibc_tm
#define strptime retrolibc_strptime
#endif

/* strtod.c */

double retrolibc_strtod(const char *s, char **endptr);

#ifdef RETROLIBC_STRTOD
#define strtod retrolibc_strtod
#endif

/* strtol.c */

long retrolibc_strtol(const char *s, char **endptr, int base);
long long retrolibc_strtoll(const char *s, char **endptr, int base);
unsigned long retrolibc_strtoul(const char *s, char **endptr, int base);
unsigned long long retrolibc_strtoull(const char *s, char **endptr, int base);

#ifdef RETROLIBC_STRTOL
#define strtol retrolibc_strtol
#define strtoll retrolibc_strtoll
#define strtoul retrolibc_strtoul
#define strtoull retrolibc_strtoull
#endif

/* tzset.c */

extern pthread_mutex_t retrolibc___tz_mutex;
extern long retrolibc___tz_std_offset;
extern const char *retrolibc___tz_std_zone;
extern long retrolibc___tz_dst_offset;
extern const char * retrolibc___tz_dst_zone;
extern int retrolibc___are_tz_rules;
extern struct tz_rule retrolibc___tz_rule_std_to_dst;
extern struct tz_rule retrolibc___tz_rule_dst_to_std;

extern int retrolibc_daylight;
extern long retrolibc_timezone;
extern char *retrolibc_tzname[2];

void retrolibc___tzset_unlocked(void);
void retrolibc_tzset(void);

#if defined(RETROLIBC_TZSET) || defined(RETROLIBC_LOCALTIME_R)

#define __tz_mutex retrolibc___tz_mutex
#define __tz_std_offset retrolibc___tz_std_offset
#define __tz_std_zone retrolibc___tz_std_zone
#define __tz_dst_offset retrolibc___tz_dst_offset
#define __tz_dst_zone retrolibc___tz_dst_zone
#define __are_tz_rules retrolibc___are_tz_rules
#define __tz_rule_std_to_dst retrolibc___tz_rule_std_to_dst
#define __tz_rule_dst_to_std retrolibc___tz_rule_dst_to_std

#define daylight retrolibc_daylight
#define timezone retrolibc_timezone
#define tzname retrolibc_tzname

#define __tzset_unlocked retrolibc___tzset_unlocked
#define tzset retrolibc_tzset

#endif

/* ulltostr.c */

char *retrolibc___ulltostr(char *buf, unsigned long long n, int base, int is_uppercase);

#ifdef RETROLIBC_ULLTOSTR
#define __ulltostr retrolibc___ulltostr
#endif

/* valloc.c */

void *retrolibc_valloc(size_t size);

#ifdef RETROLIBC_VALLOC
#define valloc retrolibc_valloc
#define malloc retrolibc_malloc
#endif

/* week_day_names.c */

#if defined(RETROLIBC_WEEK_DAY_NAMES) || defined(RETROLIBC_STRFTIME) || defined(RETROLIBC_STRPTIME) || defined(RETROLIBC_TIME)
#define __week_day_names retrolibc___week_day_names
#define __abbreviated_week_day_names retrolibc___abbreviated_week_day_names
#endif

#endif

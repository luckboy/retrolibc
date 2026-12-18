TOP_DIR = ..
DIR = libc

include $(TOP_DIR)/Vars.mk

# Variables.

CTYPE_OBJS = \
	$(BUILD_DIR)/ctype_isalnum.o \
	$(BUILD_DIR)/ctype_isalpha.o \
	$(BUILD_DIR)/ctype_isascii.o \
	$(BUILD_DIR)/ctype_iscntrl.o \
	$(BUILD_DIR)/ctype_isdigit.o \
	$(BUILD_DIR)/ctype_isgraph.o \
	$(BUILD_DIR)/ctype_islower.o \
	$(BUILD_DIR)/ctype_isprint.o \
	$(BUILD_DIR)/ctype_ispunct.o \
	$(BUILD_DIR)/ctype_isspace.o \
	$(BUILD_DIR)/ctype_isupper.o \
	$(BUILD_DIR)/ctype_isxdigit.o \
	$(BUILD_DIR)/ctype_toascii.o \
	$(BUILD_DIR)/ctype_tolower.o \
	$(BUILD_DIR)/ctype_toupper.o

FD_SET_OBJS = \
	$(BUILD_DIR)/fd_set_fd_clr.o \
	$(BUILD_DIR)/fd_set_fd_isset.o \
	$(BUILD_DIR)/fd_set_fd_set.o \
	$(BUILD_DIR)/fd_set_fd_zero.o

FILE_OBJS = \
	$(BUILD_DIR)/file_stdin.o \
	$(BUILD_DIR)/file_stdout.o \
	$(BUILD_DIR)/file_stderr.o \
	$(BUILD_DIR)/file_file_list.o \
	$(BUILD_DIR)/file_fflush_unlocked.o \
	$(BUILD_DIR)/file_fdclose_unlocked.o \
	$(BUILD_DIR)/file_mode_to_oflags.o \
	$(BUILD_DIR)/file_init_file.o \
	$(BUILD_DIR)/file_init_stdio.o \
	$(BUILD_DIR)/file_clearerr.o \
	$(BUILD_DIR)/file_fclose.o \
	$(BUILD_DIR)/file_fdopen.o \
	$(BUILD_DIR)/file_feof.o \
	$(BUILD_DIR)/file_ferror.o \
	$(BUILD_DIR)/file_fflush.o \
	$(BUILD_DIR)/file_fileno.o \
	$(BUILD_DIR)/file_flockfile.o \
	$(BUILD_DIR)/file_fopen.o \
	$(BUILD_DIR)/file_fread.o \
	$(BUILD_DIR)/file_freopen.o \
	$(BUILD_DIR)/file_fseeko.o \
	$(BUILD_DIR)/file_ftello.o \
	$(BUILD_DIR)/file_ftrylockfile.o \
	$(BUILD_DIR)/file_funlockfile.o \
	$(BUILD_DIR)/file_fwrite.o \
	$(BUILD_DIR)/file_getc_unlocked.o \
	$(BUILD_DIR)/file_popen.o \
	$(BUILD_DIR)/file_pclose.o \
	$(BUILD_DIR)/file_putc_unlocked.o \
	$(BUILD_DIR)/file_setvbuf.o \
	$(BUILD_DIR)/file_ungetc.o

SIGSET_OBJS = \
	$(BUILD_DIR)/sigset_sigaddset.o \
	$(BUILD_DIR)/sigset_sigdelset.o \
	$(BUILD_DIR)/sigset_sigemptyset.o \
	$(BUILD_DIR)/sigset_sigfillset.o \
	$(BUILD_DIR)/sigset_sigismember.o

STDIO_OBJS = \
	$(BUILD_DIR)/stdio_fgetc.o \
	$(BUILD_DIR)/stdio_fgets.o \
	$(BUILD_DIR)/stdio_fgetpos.o \
	$(BUILD_DIR)/stdio_fputc.o \
	$(BUILD_DIR)/stdio_fputs.o \
	$(BUILD_DIR)/stdio_fseek.o \
	$(BUILD_DIR)/stdio_fsetpos.o \
	$(BUILD_DIR)/stdio_ftell.o \
	$(BUILD_DIR)/stdio_getc.o \
	$(BUILD_DIR)/stdio_getchar.o \
	$(BUILD_DIR)/stdio_getchar_unlocked.o \
	$(BUILD_DIR)/stdio_gets.o \
	$(BUILD_DIR)/stdio_getw.o \
	$(BUILD_DIR)/stdio_perror.o \
	$(BUILD_DIR)/stdio_printf.o \
	$(BUILD_DIR)/stdio_putc.o \
	$(BUILD_DIR)/stdio_putchar.o \
	$(BUILD_DIR)/stdio_putchar_unlocked.o \
	$(BUILD_DIR)/stdio_puts.o \
	$(BUILD_DIR)/stdio_putw.o \
	$(BUILD_DIR)/stdio_rewind.o \
	$(BUILD_DIR)/stdio_scanf.o \
	$(BUILD_DIR)/stdio_setbuf.o \
	$(BUILD_DIR)/stdio_vprintf.o \
	$(BUILD_DIR)/stdio_vscanf.o

STDLIB_OBJS = \
	$(BUILD_DIR)/stdlib_a64l.o \
	$(BUILD_DIR)/stdlib_abs.o \
	$(BUILD_DIR)/stdlib_atof.o \
	$(BUILD_DIR)/stdlib_atoi.o \
	$(BUILD_DIR)/stdlib_atol.o \
	$(BUILD_DIR)/stdlib_atoll.o \
	$(BUILD_DIR)/stdlib_calloc.o \
	$(BUILD_DIR)/stdlib_div.o \
	$(BUILD_DIR)/stdlib_ecvt.o \
	$(BUILD_DIR)/stdlib_fcvt.o \
	$(BUILD_DIR)/stdlib_gcvt.o \
	$(BUILD_DIR)/stdlib_getenv.o \
	$(BUILD_DIR)/stdlib_getsubopt.o \
	$(BUILD_DIR)/stdlib_l64a.o \
	$(BUILD_DIR)/stdlib_labs.o \
	$(BUILD_DIR)/stdlib_ldiv.o \
	$(BUILD_DIR)/stdlib_llabs.o \
	$(BUILD_DIR)/stdlib_lldiv.o \
	$(BUILD_DIR)/stdlib_putenv.o \
	$(BUILD_DIR)/stdlib_rand_r.o
	
STRING_OBJS = \
	$(BUILD_DIR)/string_memccpy.o \
	$(BUILD_DIR)/string_memchr.o \
	$(BUILD_DIR)/string_memcmp.o \
	$(BUILD_DIR)/string_memcpy.o \
	$(BUILD_DIR)/string_memmove.o \
	$(BUILD_DIR)/string_memset.o \
	$(BUILD_DIR)/string_strcat.o \
	$(BUILD_DIR)/string_strchr.o \
	$(BUILD_DIR)/string_strcmp.o \
	$(BUILD_DIR)/string_strcoll.o \
	$(BUILD_DIR)/string_strcpy.o \
	$(BUILD_DIR)/string_strcspn.o \
	$(BUILD_DIR)/string_strdup.o \
	$(BUILD_DIR)/string_strlen.o \
	$(BUILD_DIR)/string_strncat.o \
	$(BUILD_DIR)/string_strncmp.o \
	$(BUILD_DIR)/string_strncpy.o \
	$(BUILD_DIR)/string_strpbrk.o \
	$(BUILD_DIR)/string_strrchr.o \
	$(BUILD_DIR)/string_strspn.o \
	$(BUILD_DIR)/string_strstr.o \
	$(BUILD_DIR)/string_strtok.o \
	$(BUILD_DIR)/string_strtok_r.o \
	$(BUILD_DIR)/string_strxfrm.o

STRINGS_OBJS = \
	$(BUILD_DIR)/strings_bcmp.o \
	$(BUILD_DIR)/strings_bcopy.o \
	$(BUILD_DIR)/strings_bzero.o \
	$(BUILD_DIR)/strings_ffs.o \
	$(BUILD_DIR)/strings_index.o \
	$(BUILD_DIR)/strings_rindex.o \
	$(BUILD_DIR)/strings_strcasecmp.o \
	$(BUILD_DIR)/strings_strncasecmp.o

SYSCALL_SYS_MMAN_OBJS = \
	$(BUILD_DIR)/syscall_mlock.o \
	$(BUILD_DIR)/syscall_mlockall.o \
	$(BUILD_DIR)/syscall_mmap.o \
	$(BUILD_DIR)/syscall_mprotect.o \
	$(BUILD_DIR)/syscall_mremap.o \
	$(BUILD_DIR)/syscall_msync.o \
	$(BUILD_DIR)/syscall_munlock.o \
	$(BUILD_DIR)/syscall_munmap.o

SYSCALL_SYS_RESOURCE_OBJS = \
	$(BUILD_DIR)/syscall_getpriority.o \
	$(BUILD_DIR)/syscall_getrlimit.o \
	$(BUILD_DIR)/syscall_getrusage.o \
	$(BUILD_DIR)/syscall_setpriority.o \
	$(BUILD_DIR)/syscall_setrlimit.o
	
SYSCALL_SYS_STAT_OBJS = \
	$(BUILD_DIR)/syscall_chmod.o \
	$(BUILD_DIR)/syscall_fchmod.o \
	$(BUILD_DIR)/syscall_fstat.o \
	$(BUILD_DIR)/syscall_lstat.o \
	$(BUILD_DIR)/syscall_mkdir.o \
	$(BUILD_DIR)/syscall_mkfifo.o \
	$(BUILD_DIR)/syscall_mknod.o \
	$(BUILD_DIR)/syscall_stat.o \
	$(BUILD_DIR)/syscall_umask.o

SYSCALL_SYS_TIME_OBJS = \
	$(BUILD_DIR)/syscall_getitimer.o \
	$(BUILD_DIR)/syscall_setitimer.o \
	$(BUILD_DIR)/syscall_gettimeofday.o \
	$(BUILD_DIR)/syscall_select.o \
	$(BUILD_DIR)/syscall_utimes.o
	
SYSCALL_SYS_WAIT_OBJS = \
	$(BUILD_DIR)/syscall_wait.o \
	$(BUILD_DIR)/syscall_wait3.o \
	$(BUILD_DIR)/syscall_waitpid.o
	
SYSCALL_FCNTL_OBJS = \
	$(BUILD_DIR)/syscall_creat.o \
	$(BUILD_DIR)/syscall_fcntl.o \
	$(BUILD_DIR)/syscall_open.o

SYSCALL_SIGNAL_OBJS = \
	$(BUILD_DIR)/syscall_kill.o \
	$(BUILD_DIR)/syscall_sigaction.o \
	$(BUILD_DIR)/syscall_sigaltstack.o \
	$(BUILD_DIR)/syscall_sigpending.o \
	$(BUILD_DIR)/syscall_sigprocmask.o \
	$(BUILD_DIR)/syscall_sigsuspend.o

SYSCALL_TIME_OBJS = \
	$(BUILD_DIR)/syscall_clock_getres.o \
	$(BUILD_DIR)/syscall_clock_gettime.o \
	$(BUILD_DIR)/syscall_clock_settime.o \
	$(BUILD_DIR)/syscall_nanosleep.o

SYSCALL_UNISTD_OBJS = \
	$(BUILD_DIR)/syscall_exit.o \
	$(BUILD_DIR)/syscall_access.o \
	$(BUILD_DIR)/syscall_brk.o \
	$(BUILD_DIR)/syscall_chdir.o \
	$(BUILD_DIR)/syscall_chown.o \
	$(BUILD_DIR)/syscall_close.o \
	$(BUILD_DIR)/syscall_dup.o \
	$(BUILD_DIR)/syscall_dup2.o \
	$(BUILD_DIR)/syscall_execve.o \
	$(BUILD_DIR)/syscall_fchown.o \
	$(BUILD_DIR)/syscall_fchdir.o \
	$(BUILD_DIR)/syscall_fdatasync.o \
	$(BUILD_DIR)/syscall_fork.o \
	$(BUILD_DIR)/syscall_fsync.o \
	$(BUILD_DIR)/syscall_ftruncate.o \
	$(BUILD_DIR)/syscall_getcwd.o \
	$(BUILD_DIR)/syscall_getegid.o \
	$(BUILD_DIR)/syscall_geteuid.o \
	$(BUILD_DIR)/syscall_getgid.o \
	$(BUILD_DIR)/syscall_getgroups.o \
	$(BUILD_DIR)/syscall_getpgid.o \
	$(BUILD_DIR)/syscall_getpgrp.o \
	$(BUILD_DIR)/syscall_getpid.o \
	$(BUILD_DIR)/syscall_getppid.o \
	$(BUILD_DIR)/syscall_getsid.o \
	$(BUILD_DIR)/syscall_getuid.o \
	$(BUILD_DIR)/syscall_lchown.o \
	$(BUILD_DIR)/syscall_link.o \
	$(BUILD_DIR)/syscall_lseek.o \
	$(BUILD_DIR)/syscall_nice.o \
	$(BUILD_DIR)/syscall_pause.o \
	$(BUILD_DIR)/syscall_pipe.o \
	$(BUILD_DIR)/syscall_read.o \
	$(BUILD_DIR)/syscall_readlink.o \
	$(BUILD_DIR)/syscall_rmdir.o \
	$(BUILD_DIR)/syscall_sbrk.o \
	$(BUILD_DIR)/syscall_setgid.o \
	$(BUILD_DIR)/syscall_setpgid.o \
	$(BUILD_DIR)/syscall_setpgrp.o \
	$(BUILD_DIR)/syscall_setregid.o \
	$(BUILD_DIR)/syscall_setreuid.o \
	$(BUILD_DIR)/syscall_setsid.o \
	$(BUILD_DIR)/syscall_setuid.o \
	$(BUILD_DIR)/syscall_sleep.o \
	$(BUILD_DIR)/syscall_symlink.o \
	$(BUILD_DIR)/syscall_sync.o \
	$(BUILD_DIR)/syscall_truncate.o \
	$(BUILD_DIR)/syscall_unlink.o \
	$(BUILD_DIR)/syscall_usleep.o \
	$(BUILD_DIR)/syscall_vfork.o \
	$(BUILD_DIR)/syscall_write.o

SYSCALL_OBJS = \
	$(SYSCALL_SYS_MMAN_OBJS) \
	$(SYSCALL_SYS_RESOURCE_OBJS) \
	$(SYSCALL_SYS_STAT_OBJS) \
	$(SYSCALL_SYS_TIME_OBJS) \
	$(SYSCALL_SYS_WAIT_OBJS) \
	$(SYSCALL_FCNTL_OBJS) \
	$(SYSCALL_SIGNAL_OBJS) \
	$(SYSCALL_TIME_OBJS) \
	$(SYSCALL_UNISTD_OBJS)

TIME_OBJS = \
	$(BUILD_DIR)/time_asctime.o \
	$(BUILD_DIR)/time_asctime_r.o \
	$(BUILD_DIR)/time_ctime.o \
	$(BUILD_DIR)/time_ctime_r.o \
	$(BUILD_DIR)/time_difftime.o \
	$(BUILD_DIR)/time_gmtime.o \
	$(BUILD_DIR)/time_localtime.o

OBJS = \
	$(CTYPE_OBJS) \
	$(FD_SET_OBJS) \
	$(FILE_OBJS) \
	$(SIGSET_OBJS) \
	$(STDIO_OBJS) \
	$(STDLIB_OBJS) \
	$(STRING_OBJS) \
	$(STRINGS_OBJS) \
	$(SYSCALL_OBJS) \
	$(TIME_OBJS) \
	$(BUILD_DIR)/bsearch.o \
	$(BUILD_DIR)/efcvt.o \
	$(BUILD_DIR)/fnmatch.o \
	$(BUILD_DIR)/fprintf.o \
	$(BUILD_DIR)/fscanf.o \
	$(BUILD_DIR)/getdate.o \
	$(BUILD_DIR)/getopt.o \
	$(BUILD_DIR)/glob.o \
	$(BUILD_DIR)/glob_fnmatch.o \
	$(BUILD_DIR)/gmtime_r.o \
	$(BUILD_DIR)/localtime_r.o \
	$(BUILD_DIR)/malloc.o \
	$(BUILD_DIR)/month_names.o \
	$(BUILD_DIR)/nosys_getcwd.o \
	$(BUILD_DIR)/qsort.o \
	$(BUILD_DIR)/rand.o \
	$(BUILD_DIR)/random.o \
	$(BUILD_DIR)/regex.o \
	$(BUILD_DIR)/strerror.o \
	$(BUILD_DIR)/strftime.o \
	$(BUILD_DIR)/strptime.o \
	$(BUILD_DIR)/strtod.o \
	$(BUILD_DIR)/strtol.o \
	$(BUILD_DIR)/sys_errlist.o \
	$(BUILD_DIR)/tzset.o \
	$(BUILD_DIR)/ulltostr.o \
	$(BUILD_DIR)/valloc.o \
	$(BUILD_DIR)/week_day_names.o

ifeq ($(TARGET_SYS), linux)
OBJS += $(BUILD_DIR)/restorer.o
endif
	
DEPS = $(addsuffix .d, $(OBJS))
	
TEST_CTYPE_OBJS = \
	$(TEST_BUILD_DIR)/ctype_isalnum.o \
	$(TEST_BUILD_DIR)/ctype_isalpha.o \
	$(TEST_BUILD_DIR)/ctype_isascii.o \
	$(TEST_BUILD_DIR)/ctype_iscntrl.o \
	$(TEST_BUILD_DIR)/ctype_isdigit.o \
	$(TEST_BUILD_DIR)/ctype_isgraph.o \
	$(TEST_BUILD_DIR)/ctype_islower.o \
	$(TEST_BUILD_DIR)/ctype_isprint.o \
	$(TEST_BUILD_DIR)/ctype_ispunct.o \
	$(TEST_BUILD_DIR)/ctype_isspace.o \
	$(TEST_BUILD_DIR)/ctype_isupper.o \
	$(TEST_BUILD_DIR)/ctype_isxdigit.o \
	$(TEST_BUILD_DIR)/ctype_toascii.o \
	$(TEST_BUILD_DIR)/ctype_tolower.o \
	$(TEST_BUILD_DIR)/ctype_toupper.o

TEST_FD_SET_OBJS = \
	$(TEST_BUILD_DIR)/fd_set_fd_clr.o \
	$(TEST_BUILD_DIR)/fd_set_fd_isset.o \
	$(TEST_BUILD_DIR)/fd_set_fd_set.o \
	$(TEST_BUILD_DIR)/fd_set_fd_zero.o

TEST_FILE_OBJS = \
	$(TEST_BUILD_DIR)/file_stdin.o \
	$(TEST_BUILD_DIR)/file_stdout.o \
	$(TEST_BUILD_DIR)/file_stderr.o \
	$(TEST_BUILD_DIR)/file_file_list.o \
	$(TEST_BUILD_DIR)/file_fflush_unlocked.o \
	$(TEST_BUILD_DIR)/file_fdclose_unlocked.o \
	$(TEST_BUILD_DIR)/file_mode_to_oflags.o \
	$(TEST_BUILD_DIR)/file_init_file.o \
	$(TEST_BUILD_DIR)/file_init_stdio.o \
	$(TEST_BUILD_DIR)/file_clearerr.o \
	$(TEST_BUILD_DIR)/file_fclose.o \
	$(TEST_BUILD_DIR)/file_fdopen.o \
	$(TEST_BUILD_DIR)/file_feof.o \
	$(TEST_BUILD_DIR)/file_ferror.o \
	$(TEST_BUILD_DIR)/file_fflush.o \
	$(TEST_BUILD_DIR)/file_fileno.o \
	$(TEST_BUILD_DIR)/file_flockfile.o \
	$(TEST_BUILD_DIR)/file_fopen.o \
	$(TEST_BUILD_DIR)/file_fread.o \
	$(TEST_BUILD_DIR)/file_freopen.o \
	$(TEST_BUILD_DIR)/file_fseeko.o \
	$(TEST_BUILD_DIR)/file_ftello.o \
	$(TEST_BUILD_DIR)/file_ftrylockfile.o \
	$(TEST_BUILD_DIR)/file_funlockfile.o \
	$(TEST_BUILD_DIR)/file_fwrite.o \
	$(TEST_BUILD_DIR)/file_getc_unlocked.o \
	$(TEST_BUILD_DIR)/file_popen.o \
	$(TEST_BUILD_DIR)/file_pclose.o \
	$(TEST_BUILD_DIR)/file_putc_unlocked.o \
	$(TEST_BUILD_DIR)/file_setvbuf.o \
	$(TEST_BUILD_DIR)/file_ungetc.o

TEST_SIGSET_OBJS = \
	$(TEST_BUILD_DIR)/sigset_sigaddset.o \
	$(TEST_BUILD_DIR)/sigset_sigdelset.o \
	$(TEST_BUILD_DIR)/sigset_sigemptyset.o \
	$(TEST_BUILD_DIR)/sigset_sigfillset.o \
	$(TEST_BUILD_DIR)/sigset_sigismember.o

TEST_STDIO_OBJS = \
	$(TEST_BUILD_DIR)/stdio_fgetc.o \
	$(TEST_BUILD_DIR)/stdio_fgets.o \
	$(TEST_BUILD_DIR)/stdio_fgetpos.o \
	$(TEST_BUILD_DIR)/stdio_fputc.o \
	$(TEST_BUILD_DIR)/stdio_fputs.o \
	$(TEST_BUILD_DIR)/stdio_fseek.o \
	$(TEST_BUILD_DIR)/stdio_fsetpos.o \
	$(TEST_BUILD_DIR)/stdio_ftell.o \
	$(TEST_BUILD_DIR)/stdio_getc.o \
	$(TEST_BUILD_DIR)/stdio_getchar.o \
	$(TEST_BUILD_DIR)/stdio_getchar_unlocked.o \
	$(TEST_BUILD_DIR)/stdio_gets.o \
	$(TEST_BUILD_DIR)/stdio_getw.o \
	$(TEST_BUILD_DIR)/stdio_perror.o \
	$(TEST_BUILD_DIR)/stdio_printf.o \
	$(TEST_BUILD_DIR)/stdio_putc.o \
	$(TEST_BUILD_DIR)/stdio_putchar.o \
	$(TEST_BUILD_DIR)/stdio_putchar_unlocked.o \
	$(TEST_BUILD_DIR)/stdio_puts.o \
	$(TEST_BUILD_DIR)/stdio_putw.o \
	$(TEST_BUILD_DIR)/stdio_rewind.o \
	$(TEST_BUILD_DIR)/stdio_scanf.o \
	$(TEST_BUILD_DIR)/stdio_setbuf.o \
	$(TEST_BUILD_DIR)/stdio_vprintf.o \
	$(TEST_BUILD_DIR)/stdio_vscanf.o
	
TEST_STDLIB_OBJS = \
	$(TEST_BUILD_DIR)/stdlib_a64l.o \
	$(TEST_BUILD_DIR)/stdlib_abs.o \
	$(TEST_BUILD_DIR)/stdlib_atof.o \
	$(TEST_BUILD_DIR)/stdlib_atoi.o \
	$(TEST_BUILD_DIR)/stdlib_atol.o \
	$(TEST_BUILD_DIR)/stdlib_atoll.o \
	$(TEST_BUILD_DIR)/stdlib_calloc.o \
	$(TEST_BUILD_DIR)/stdlib_div.o \
	$(TEST_BUILD_DIR)/stdlib_ecvt.o \
	$(TEST_BUILD_DIR)/stdlib_fcvt.o \
	$(TEST_BUILD_DIR)/stdlib_gcvt.o \
	$(TEST_BUILD_DIR)/stdlib_getenv.o \
	$(TEST_BUILD_DIR)/stdlib_getsubopt.o \
	$(TEST_BUILD_DIR)/stdlib_l64a.o \
	$(TEST_BUILD_DIR)/stdlib_labs.o \
	$(TEST_BUILD_DIR)/stdlib_ldiv.o \
	$(TEST_BUILD_DIR)/stdlib_llabs.o \
	$(TEST_BUILD_DIR)/stdlib_lldiv.o \
	$(TEST_BUILD_DIR)/stdlib_putenv.o \
	$(TEST_BUILD_DIR)/stdlib_rand_r.o

TEST_STRING_OBJS = \
	$(TEST_BUILD_DIR)/string_memccpy.o \
	$(TEST_BUILD_DIR)/string_memchr.o \
	$(TEST_BUILD_DIR)/string_memcmp.o \
	$(TEST_BUILD_DIR)/string_memcpy.o \
	$(TEST_BUILD_DIR)/string_memmove.o \
	$(TEST_BUILD_DIR)/string_memset.o \
	$(TEST_BUILD_DIR)/string_strcat.o \
	$(TEST_BUILD_DIR)/string_strchr.o \
	$(TEST_BUILD_DIR)/string_strcmp.o \
	$(TEST_BUILD_DIR)/string_strcoll.o \
	$(TEST_BUILD_DIR)/string_strcpy.o \
	$(TEST_BUILD_DIR)/string_strcspn.o \
	$(TEST_BUILD_DIR)/string_strdup.o \
	$(TEST_BUILD_DIR)/string_strlen.o \
	$(TEST_BUILD_DIR)/string_strncat.o \
	$(TEST_BUILD_DIR)/string_strncmp.o \
	$(TEST_BUILD_DIR)/string_strncpy.o \
	$(TEST_BUILD_DIR)/string_strpbrk.o \
	$(TEST_BUILD_DIR)/string_strrchr.o \
	$(TEST_BUILD_DIR)/string_strspn.o \
	$(TEST_BUILD_DIR)/string_strstr.o \
	$(TEST_BUILD_DIR)/string_strtok.o \
	$(TEST_BUILD_DIR)/string_strtok_r.o \
	$(TEST_BUILD_DIR)/string_strxfrm.o

TEST_STRINGS_OBJS = \
	$(TEST_BUILD_DIR)/strings_bcmp.o \
	$(TEST_BUILD_DIR)/strings_bcopy.o \
	$(TEST_BUILD_DIR)/strings_bzero.o \
	$(TEST_BUILD_DIR)/strings_ffs.o \
	$(TEST_BUILD_DIR)/strings_index.o \
	$(TEST_BUILD_DIR)/strings_rindex.o \
	$(TEST_BUILD_DIR)/strings_strcasecmp.o \
	$(TEST_BUILD_DIR)/strings_strncasecmp.o

TEST_SYSCALL_SYS_MMAN_OBJS = \
	$(TEST_BUILD_DIR)/syscall_mlock.o \
	$(TEST_BUILD_DIR)/syscall_mlockall.o \
	$(TEST_BUILD_DIR)/syscall_mmap.o \
	$(TEST_BUILD_DIR)/syscall_mprotect.o \
	$(TEST_BUILD_DIR)/syscall_mremap.o \
	$(TEST_BUILD_DIR)/syscall_msync.o \
	$(TEST_BUILD_DIR)/syscall_munlock.o \
	$(TEST_BUILD_DIR)/syscall_munmap.o

TEST_SYSCALL_SYS_RESOURCE_OBJS = \
	$(TEST_BUILD_DIR)/syscall_getpriority.o \
	$(TEST_BUILD_DIR)/syscall_getrlimit.o \
	$(TEST_BUILD_DIR)/syscall_getrusage.o \
	$(TEST_BUILD_DIR)/syscall_setpriority.o \
	$(TEST_BUILD_DIR)/syscall_setrlimit.o

TEST_SYSCALL_SYS_STAT_OBJS = \
	$(TEST_BUILD_DIR)/syscall_chmod.o \
	$(TEST_BUILD_DIR)/syscall_fchmod.o \
	$(TEST_BUILD_DIR)/syscall_fstat.o \
	$(TEST_BUILD_DIR)/syscall_lstat.o \
	$(TEST_BUILD_DIR)/syscall_mkdir.o \
	$(TEST_BUILD_DIR)/syscall_mkfifo.o \
	$(TEST_BUILD_DIR)/syscall_mknod.o \
	$(TEST_BUILD_DIR)/syscall_stat.o \
	$(TEST_BUILD_DIR)/syscall_umask.o

TEST_SYSCALL_SYS_TIME_OBJS = \
	$(TEST_BUILD_DIR)/syscall_getitimer.o \
	$(TEST_BUILD_DIR)/syscall_setitimer.o \
	$(TEST_BUILD_DIR)/syscall_gettimeofday.o \
	$(TEST_BUILD_DIR)/syscall_select.o \
	$(TEST_BUILD_DIR)/syscall_utimes.o

TEST_SYSCALL_SYS_WAIT_OBJS = \
	$(TEST_BUILD_DIR)/syscall_wait.o \
	$(TEST_BUILD_DIR)/syscall_wait3.o \
	$(TEST_BUILD_DIR)/syscall_waitpid.o	

TEST_SYSCALL_FCNTL_OBJS = \
	$(TEST_BUILD_DIR)/syscall_creat.o \
	$(TEST_BUILD_DIR)/syscall_fcntl.o \
	$(TEST_BUILD_DIR)/syscall_open.o

TEST_SYSCALL_SIGNAL_OBJS = \
	$(TEST_BUILD_DIR)/syscall_kill.o \
	$(TEST_BUILD_DIR)/syscall_sigaction.o \
	$(TEST_BUILD_DIR)/syscall_sigaltstack.o \
	$(TEST_BUILD_DIR)/syscall_sigpending.o \
	$(TEST_BUILD_DIR)/syscall_sigprocmask.o \
	$(TEST_BUILD_DIR)/syscall_sigsuspend.o

TEST_SYSCALL_TIME_OBJS = \
	$(TEST_BUILD_DIR)/syscall_clock_getres.o \
	$(TEST_BUILD_DIR)/syscall_clock_gettime.o \
	$(TEST_BUILD_DIR)/syscall_clock_settime.o \
	$(TEST_BUILD_DIR)/syscall_nanosleep.o
	
TEST_SYSCALL_UNISTD_OBJS = \
	$(TEST_BUILD_DIR)/syscall_exit.o \
	$(TEST_BUILD_DIR)/syscall_access.o \
	$(TEST_BUILD_DIR)/syscall_brk.o \
	$(TEST_BUILD_DIR)/syscall_chdir.o \
	$(TEST_BUILD_DIR)/syscall_chown.o \
	$(TEST_BUILD_DIR)/syscall_close.o \
	$(TEST_BUILD_DIR)/syscall_dup.o \
	$(TEST_BUILD_DIR)/syscall_dup2.o \
	$(TEST_BUILD_DIR)/syscall_execve.o \
	$(TEST_BUILD_DIR)/syscall_fchown.o \
	$(TEST_BUILD_DIR)/syscall_fchdir.o \
	$(TEST_BUILD_DIR)/syscall_fdatasync.o \
	$(TEST_BUILD_DIR)/syscall_fork.o \
	$(TEST_BUILD_DIR)/syscall_fsync.o \
	$(TEST_BUILD_DIR)/syscall_ftruncate.o \
	$(TEST_BUILD_DIR)/syscall_getcwd.o \
	$(TEST_BUILD_DIR)/syscall_getegid.o \
	$(TEST_BUILD_DIR)/syscall_geteuid.o \
	$(TEST_BUILD_DIR)/syscall_getgid.o \
	$(TEST_BUILD_DIR)/syscall_getgroups.o \
	$(TEST_BUILD_DIR)/syscall_getpgid.o \
	$(TEST_BUILD_DIR)/syscall_getpgrp.o \
	$(TEST_BUILD_DIR)/syscall_getpid.o \
	$(TEST_BUILD_DIR)/syscall_getppid.o \
	$(TEST_BUILD_DIR)/syscall_getsid.o \
	$(TEST_BUILD_DIR)/syscall_getuid.o \
	$(TEST_BUILD_DIR)/syscall_lchown.o \
	$(TEST_BUILD_DIR)/syscall_link.o \
	$(TEST_BUILD_DIR)/syscall_lseek.o \
	$(TEST_BUILD_DIR)/syscall_nice.o \
	$(TEST_BUILD_DIR)/syscall_pause.o \
	$(TEST_BUILD_DIR)/syscall_pipe.o \
	$(TEST_BUILD_DIR)/syscall_read.o \
	$(TEST_BUILD_DIR)/syscall_readlink.o \
	$(TEST_BUILD_DIR)/syscall_rmdir.o \
	$(TEST_BUILD_DIR)/syscall_sbrk.o \
	$(TEST_BUILD_DIR)/syscall_setgid.o \
	$(TEST_BUILD_DIR)/syscall_setpgid.o \
	$(TEST_BUILD_DIR)/syscall_setpgrp.o \
	$(TEST_BUILD_DIR)/syscall_setregid.o \
	$(TEST_BUILD_DIR)/syscall_setreuid.o \
	$(TEST_BUILD_DIR)/syscall_setsid.o \
	$(TEST_BUILD_DIR)/syscall_setuid.o \
	$(TEST_BUILD_DIR)/syscall_sleep.o \
	$(TEST_BUILD_DIR)/syscall_symlink.o \
	$(TEST_BUILD_DIR)/syscall_sync.o \
	$(TEST_BUILD_DIR)/syscall_truncate.o \
	$(TEST_BUILD_DIR)/syscall_unlink.o \
	$(TEST_BUILD_DIR)/syscall_usleep.o \
	$(TEST_BUILD_DIR)/syscall_vfork.o \
	$(TEST_BUILD_DIR)/syscall_write.o

TEST_SYSCALL_OBJS = \
	$(TEST_SYSCALL_SYS_MMAN_OBJS) \
	$(TEST_SYSCALL_SYS_RESOURCE_OBJS) \
	$(TEST_SYSCALL_SYS_STAT_OBJS) \
	$(TEST_SYSCALL_SYS_TIME_OBJS) \
	$(TEST_SYSCALL_SYS_WAIT_OBJS) \
	$(TEST_SYSCALL_FCNTL_OBJS) \
	$(TEST_SYSCALL_SIGNAL_OBJS) \
	$(TEST_SYSCALL_TIME_OBJS) \
	$(TEST_SYSCALL_UNISTD_OBJS)

TEST_TIME_OBJS = \
	$(TEST_BUILD_DIR)/time_asctime.o \
	$(TEST_BUILD_DIR)/time_asctime_r.o \
	$(TEST_BUILD_DIR)/time_ctime.o \
	$(TEST_BUILD_DIR)/time_ctime_r.o \
	$(TEST_BUILD_DIR)/time_difftime.o \
	$(TEST_BUILD_DIR)/time_gmtime.o \
	$(TEST_BUILD_DIR)/time_localtime.o

TEST_OBJS = \
	$(TEST_BUILD_DIR)/test_file_helpers.o \
	$(TEST_CTYPE_OBJS) \
	$(TEST_BUILD_DIR)/test_ctype_suite.o \
	$(TEST_FD_SET_OBJS) \
	$(TEST_FILE_OBJS) \
	$(TEST_BUILD_DIR)/test_file_suite.o \
	$(TEST_SIGSET_OBJS) \
	$(TEST_STDIO_OBJS) \
	$(TEST_BUILD_DIR)/test_stdio_suite.o \
	$(TEST_STDLIB_OBJS) \
	$(TEST_BUILD_DIR)/test_stdlib_suite.o \
	$(TEST_STRING_OBJS) \
	$(TEST_BUILD_DIR)/test_string_suite.o \
	$(TEST_STRINGS_OBJS) \
	$(TEST_BUILD_DIR)/test_strings_suite.o \
	$(TEST_SYSCALL_OBJS) \
	$(TEST_BUILD_DIR)/test_syscall_suite.o \
	$(TEST_TIME_OBJS) \
	$(TEST_BUILD_DIR)/test_time_suite.o \
	$(TEST_BUILD_DIR)/bsearch.o \
	$(TEST_BUILD_DIR)/test_bsearch_suite.o \
	$(TEST_BUILD_DIR)/efcvt.o \
	$(TEST_BUILD_DIR)/test_efcvt_suite.o \
	$(TEST_BUILD_DIR)/fnmatch.o \
	$(TEST_BUILD_DIR)/test_fnmatch_suite.o \
	$(TEST_BUILD_DIR)/fprintf.o \
	$(TEST_BUILD_DIR)/test_fprintf_suite.o \
	$(TEST_BUILD_DIR)/fscanf.o \
	$(TEST_BUILD_DIR)/test_fscanf_suite.o \
	$(TEST_BUILD_DIR)/getdate.o \
	$(TEST_BUILD_DIR)/test_getdate_suite.o \
	$(TEST_BUILD_DIR)/getopt.o \
	$(TEST_BUILD_DIR)/test_getopt_suite.o \
	$(TEST_BUILD_DIR)/glob.o \
	$(TEST_BUILD_DIR)/test_glob_suite.o \
	$(TEST_BUILD_DIR)/glob_fnmatch.o \
	$(TEST_BUILD_DIR)/test_glob_fnmatch_suite.o \
	$(TEST_BUILD_DIR)/gmtime_r.o \
	$(TEST_BUILD_DIR)/test_gmtime_r_suite.o \
	$(TEST_BUILD_DIR)/localtime_r.o \
	$(TEST_BUILD_DIR)/test_localtime_r_suite.o \
	$(TEST_BUILD_DIR)/malloc.o \
	$(TEST_BUILD_DIR)/test_malloc_suite.o \
	$(TEST_BUILD_DIR)/month_names.o \
	$(TEST_BUILD_DIR)/nosys_getcwd.o \
	$(TEST_BUILD_DIR)/test_nosys_getcwd_suite.o \
	$(TEST_BUILD_DIR)/qsort.o \
	$(TEST_BUILD_DIR)/test_qsort_suite.o \
	$(TEST_BUILD_DIR)/regex.o \
	$(TEST_BUILD_DIR)/test_regex_suite.o \
	$(TEST_BUILD_DIR)/strerror.o \
	$(TEST_BUILD_DIR)/test_strerror_suite.o \
	$(TEST_BUILD_DIR)/strftime.o \
	$(TEST_BUILD_DIR)/test_strftime_suite.o \
	$(TEST_BUILD_DIR)/strptime.o \
	$(TEST_BUILD_DIR)/test_strptime_suite.o \
	$(TEST_BUILD_DIR)/strtod.o \
	$(TEST_BUILD_DIR)/test_strtod_suite.o \
	$(TEST_BUILD_DIR)/strtol.o \
	$(TEST_BUILD_DIR)/test_strtol_suite.o \
	$(TEST_BUILD_DIR)/sys_errlist.o \
	$(TEST_BUILD_DIR)/tzset.o \
	$(TEST_BUILD_DIR)/test_tzset_suite.o \
	$(TEST_BUILD_DIR)/ulltostr.o \
	$(TEST_BUILD_DIR)/test_ulltostr_suite.o \
	$(TEST_BUILD_DIR)/valloc.o \
	$(TEST_BUILD_DIR)/test_valloc_suite.o \
	$(TEST_BUILD_DIR)/week_day_names.o \
	$(TEST_BUILD_DIR)/test.o

ifeq ($(HOST_SYS), linux)
TEST_OBJS += $(TEST_BUILD_DIR)/restorer.o
endif
	
TEST_DEPS = $(addsuffix .d, $(TEST_OBJS))

LIB = $(BUILD_DIR)/libc.a

TEST = $(TEST_BUILD_DIR)/test

# Rules for target objects.

$(BUILD_DIR)/ctype_%.o: ctype.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<
endif

$(BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/file_%.o: file.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<
endif

$(BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<
	
$(BUILD_DIR)/stdio_%.o: stdio.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<
	
$(BUILD_DIR)/stdlib_%.o: stdlib.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/string_%.o: string.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/strings_%.o: strings.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<
endif

$(BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

$(BUILD_DIR)/time_%.o: time.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -c -o $@ $<

# Rules for target dependencies.

$(BUILD_DIR)/ctype_%.o.d: ctype.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/ctype_$*.o $< > $@

$(BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/fd_set_$*.o $< > $@

$(BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/fd_set_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/fd_set_$*.o $< > $@
endif

$(BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/fd_set.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/fd_set_$*.o $< > $@

$(BUILD_DIR)/file_%.o.d: file.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/file_$*.o $< > $@

$(BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/fd_set_$*.o $< > $@

$(BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/sigset_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/sigset_$*.o $< > $@
endif

$(BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/sigset.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/sigset_$*.o $< > $@

$(BUILD_DIR)/stdio_%.o.d: stdio.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/stdio_$*.o $< > $@
	
$(BUILD_DIR)/stdlib_%.o.d: stdlib.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/stdlib_$*.o $< > $@

$(BUILD_DIR)/string_%.o.d: string.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/string_$*.o $< > $@

$(BUILD_DIR)/strings_%.o.d: strings.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/strings_$*.o $< > $@

$(BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.S $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/syscall_$*.o $< > $@

$(BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/syscall_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/syscall_$*.o $< > $@
endif

$(BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/syscall.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/syscall_$*.o $< > $@

$(BUILD_DIR)/time_%.o.d: time.c $(BUILD_DIR)/.empty
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) -DL_$* -MM -MT $(BUILD_DIR)/time_$*.o $< > $@

# Rules for host objects.

$(TEST_BUILD_DIR)/ctype_%.o: ctype.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/fd_set.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<
endif

$(TEST_BUILD_DIR)/fd_set_%.o: sys/$(TARGET_SYS)/fd_set.c $(BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/file_%.o: file.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/sigset.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<
endif

$(TEST_BUILD_DIR)/sigset_%.o: sys/$(TARGET_SYS)/sigset.c $(BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/stdio_%.o: stdio.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/stdlib_%.o: stdlib.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/string_%.o: string.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/strings_%.o: strings.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/syscall.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<
endif

$(TEST_BUILD_DIR)/syscall_%.o: sys/$(TARGET_SYS)/syscall.c $(BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

$(TEST_BUILD_DIR)/time_%.o: time.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -c -o $@ $<

# Rules for host dependencies.

$(TEST_BUILD_DIR)/ctype_%.o.d: ctype.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/ctype_$*.o $< > $@

$(TEST_BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/fd_set_$*.o $< > $@

$(TEST_BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/fd_set.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/fd_set_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/fd_set.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/fd_set_$*.o $< > $@
endif

$(TEST_BUILD_DIR)/fd_set_%.o.d: sys/$(TARGET_SYS)/fd_set.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/fd_set_$*.o $< > $@
	
$(TEST_BUILD_DIR)/file_%.o.d: file.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/stdlib_$*.o $< > $@

$(TEST_BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/sigset_$*.o $< > $@

$(TEST_BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/sigset.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/sigset_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/sigset.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/sigset_$*.o $< > $@
endif

$(TEST_BUILD_DIR)/sigset_%.o.d: sys/$(TARGET_SYS)/sigset.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/sigset_$*.o $< > $@

$(TEST_BUILD_DIR)/stdio_%.o.d: stdio.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/stdlib_$*.o $< > $@

$(TEST_BUILD_DIR)/stdlib_%.o.d: stdlib.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/stdlib_$*.o $< > $@

$(TEST_BUILD_DIR)/string_%.o.d: string.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/string_$*.o $< > $@

$(TEST_BUILD_DIR)/strings_%.o.d: strings.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/strings_$*.o $< > $@

$(TEST_BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.S $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/syscall_$*.o $< > $@

$(TEST_BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_ARCH)/syscall.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/syscall_$*.o $< > $@

ifdef TARGET_COMMON_ARCH
$(TEST_BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/$(TARGET_COMMON_ARCH)/syscall.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/syscall_$*.o $< > $@
endif

$(TEST_BUILD_DIR)/syscall_%.o.d: sys/$(TARGET_SYS)/syscall.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/syscall_$*.o $< > $@

$(TEST_BUILD_DIR)/time_%.o.d: time.c $(TEST_BUILD_DIR)/.empty
	$(HOSTCC) $(HOSTCFLAGS) -DL_$* -MM -MT $(TEST_BUILD_DIR)/time_$*.o $< > $@
	
include $(TOP_DIR)/Rules.mk

# Rules.

all: $(LIB)

$(BUILD_DIR)/.empty:
	mkdir -p $(BUILD_DIR)
	touch $(BUILD_DIR)/.empty

$(TEST_BUILD_DIR)/.empty:
	mkdir -p $(TEST_BUILD_DIR)
	touch $(TEST_BUILD_DIR)/.empty

$(LIB): $(OBJS)
	$(AR) -rc $(LIB) $(OBJS)
	$(AR) -ts $(LIB)

$(TEST): $(TEST_OBJS)
	$(HOSTCC) $(HOSTLDFLAGS) -o $(TEST) $(TEST_OBJS) $(HOSTLIBS)

gen_config:
	@echo -n

test: $(TEST)
	@echo -n

run_test: test
	./$(TEST)

clean:
	rm -f $(LIB) $(OBJS)

clean_test:
	rm -f $(TEST) $(TEST_OBJS)

clean_deps:
	rm -f $(DEPS)
	rm -f $(TEST_DEPS)

clean_config:
	@echo -n

include $(DEPS) $(TEST_DEPS)

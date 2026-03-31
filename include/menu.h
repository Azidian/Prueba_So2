#ifndef MENU_H
#define MENU_H

#include <stddef.h>     /* Para size_t */
#include <sys/types.h>  /* Para off_t */

/* ── Constantes compartidas ── */
#define MAX_FILES       1024
#define DEFAULT_BACKUP  "./backups"
#define HIST_FILE       "./backups/.historial.log"
#define LINE_W          64

/* ── Colores ANSI ── */
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_GREEN   "\033[32m"
#define C_YELLOW  "\033[33m"
#define C_CYAN    "\033[36m"
#define C_RED     "\033[31m"
#define C_DIM     "\033[2m"

/* ── Registro de un archivo ── */
typedef struct {
    char   src_path[512];
    char   dst_path[512];
    char   name[256];
    int    strategy;
    int    strategy_rec;
    int    status;
    double time_used;
    off_t  size;
    int    needs_copy;
    char   change_reason[32];
} FileRecord;

/* ── Prototipos ── */
void banner(void);
void sep(const char *s, int w);
int  ensure_dir(const char *path);
int  read_line(const char *prompt, char *buf, size_t sz);

void menu_create_file(void);
void menu_backup_file(void);
void menu_backup_dir(void);
void menu_historial(void);
void menu_benchmark(void);

#endif /* MENU_H */
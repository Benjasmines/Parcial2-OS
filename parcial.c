#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <libgen.h>
#include <limits.h>

/* ============================================================
 * PARTICIPANTES DEL PROYECTO:
 * - Max Coñoman
 * - Thomas Innocenti
 * - Martin
 * - Benjamin Uribe
 * ============================================================ */

static char base_dir[PATH_MAX];
__attribute__((constructor))
static void init_base_dir(void) {
    char *path = strdup(__FILE__);
    char *dir = dirname(path);
    strncpy(base_dir, dir, PATH_MAX - 1);
    base_dir[PATH_MAX - 1] = '\0';
    free(path);
}

static char ruta_original[PATH_MAX];
static char dir_respaldos[PATH_MAX];
static char ruta_respaldo[PATH_MAX];
static char ruta_temporal[PATH_MAX];
static void construir_rutas(void) {
    snprintf(ruta_original, PATH_MAX, "%s/calificaciones.txt", base_dir);
    snprintf(dir_respaldos, PATH_MAX, "%s/respaldos", base_dir);
    snprintf(ruta_respaldo, PATH_MAX, "%s/respaldos/calificaciones_backup.txt", base_dir);
    snprintf(ruta_temporal, PATH_MAX, "%s/calificaciones_temp.txt", base_dir);
}
#define ARCHIVO_ORIGINAL     ruta_original
#define DIR_RESPALDOS        dir_respaldos
#define ARCHIVO_RESPALDO     ruta_respaldo
#define ARCHIVO_TEMPORAL     ruta_temporal

int crearDocumento(void) {
    FILE *archivo = fopen(ARCHIVO_ORIGINAL, "w");
    if (archivo == NULL) { perror("Error al crear calificaciones.txt"); return -1; }
    const char *estudiantes[] = {
        "Juan Perez, 6.5", "Maria Gonzalez, 5.8", "Lucas Almonacid, 6.9",
        "Sofia Martinez, 6.2", "Diego Rojas, 5.4", "Valentina Silva, 6.7",
        "Mateo Vargas, 5.1", "Camila Castro, 6.0", "Sebastian Soto, 4.9",
        "Isidora Morales, 6.4", "Tomas Herrera, 5.6", "Antonia Paredes, 6.8",
        "Benjamín Fuentes, 5.3", "Florencia Navarro, 6.1", "Vicente Lagos, 5.9"
    };
    int total = (int)(sizeof(estudiantes) / sizeof(estudiantes[0]));
    for (int i = 0; i < total; i++) {
        if (fprintf(archivo, "%s\n", estudiantes[i]) < 0) {
            perror("Error al escribir en calificaciones.txt"); fclose(archivo); return -1;
        }
    }
    if (fclose(archivo) != 0) { perror("Error al cerrar calificaciones.txt"); return -1; }
    printf("[OK] Archivo '%s' creado con %d registros.\n", ARCHIVO_ORIGINAL, total);
    return 0;
}

int crearDirectorioRespaldos(void) {
    struct stat info;
    if (stat(DIR_RESPALDOS, &info) == 0) return 0;
    if (mkdir(DIR_RESPALDOS, 0755) != 0) { perror("Error al crear el directorio respaldos"); return -1; }
    printf("[OK] Directorio '%s' creado con permisos 0755.\n", DIR_RESPALDOS);
    return 0;
}

int copiarArchivo(const char *ruta_origen, const char *ruta_destino) {
    FILE *origen = fopen(ruta_origen, "rb");
    FILE *destino = fopen(ruta_destino, "wb");
    char buffer[1024];
    size_t cantidad;
    if (origen == NULL || destino == NULL) {
        perror("Error al abrir archivos para copiar");
        if (origen) fclose(origen); if (destino) fclose(destino); return -1;
    }
    while ((cantidad = fread(buffer, 1, sizeof(buffer), origen)) > 0) {
        if (fwrite(buffer, 1, cantidad, destino) != cantidad) {
            perror("Error al escribir durante la copia"); fclose(origen); fclose(destino); return -1;
        }
    }
    if (ferror(origen)) { printf("Error durante la lectura de '%s'.\n", ruta_origen); fclose(origen); fclose(destino); return -1; }
    if (fclose(origen) != 0 || fclose(destino) != 0) { perror("Error al cerrar los archivos"); return -1; }
    return 0;
}

int generarRespaldo(void) {
    if (crearDirectorioRespaldos() != 0) return -1;
    if (copiarArchivo(ARCHIVO_ORIGINAL, ARCHIVO_RESPALDO) != 0) { printf("[ERROR] No se pudo generar el respaldo.\n"); return -1; }
    printf("[OK] Respaldo generado en '%s'.\n", ARCHIVO_RESPALDO);
    return 0;
}

int verificarIntegridad(const char *ruta1, const char *ruta2) {
    FILE *f1 = fopen(ruta1, "rb");
    FILE *f2 = fopen(ruta2, "rb");
    if (f1 == NULL || f2 == NULL) { perror("Error al abrir archivos para verificar integridad"); if (f1) fclose(f1); if (f2) fclose(f2); return 0; }
    int c1, c2, iguales = 1;
    do { c1 = fgetc(f1); c2 = fgetc(f2); if (c1 != c2) { iguales = 0; break; } } while (c1 != EOF && c2 != EOF);
    fclose(f1); fclose(f2);
    return iguales;
}

int simularPerdida(void) {
    FILE *archivo = fopen(ARCHIVO_ORIGINAL, "w");
    if (archivo == NULL) { perror("Error al modificar calificaciones.txt"); return -1; }
    fprintf(archivo, "Juan Perez, 6.5\n");
    fprintf(archivo, "Maria Gonzalez, 5.8\n");
    fprintf(archivo, "Lucas Almonacid, 6.9\n");
    if (fclose(archivo) != 0) { perror("Error al cerrar calificaciones.txt tras simular perdida"); return -1; }
    printf("\n[ALERTA] Perdida simulada: '%s' fue modificado y perdio registros.\n", ARCHIVO_ORIGINAL);
    return 0;
}

int restaurarDocumento(void) {
    if (copiarArchivo(ARCHIVO_RESPALDO, ARCHIVO_TEMPORAL) != 0) { printf("[ERROR] Fallo la copia al archivo temporal.\n"); return -1; }
    if (rename(ARCHIVO_TEMPORAL, ARCHIVO_ORIGINAL) != 0) { perror("Error al reemplazar el archivo original con el temporal"); return -1; }
    printf("[OK] Documento '%s' restaurado desde '%s'.\n", ARCHIVO_ORIGINAL, ARCHIVO_RESPALDO);
    return 0;
}

int mostrarContenido(const char *ruta) {
    FILE *archivo = fopen(ruta, "r");
    char linea[256];
    int contador = 0;
    if (archivo == NULL) { perror("Error al abrir el archivo para lectura"); return -1; }
    printf("\n--- Contenido de '%s' ---\n", ruta);
    while (fgets(linea, sizeof(linea), archivo) != NULL) { contador++; printf("%2d. %s", contador, linea); }
    printf("----------------------------------------\n");
    printf("Total de registros leidos: %d\n", contador);
    fclose(archivo);
    return 0;
}

/* ============================================================
 * GESTIÓN DE PERMISOS - AUTOR: Benjamin Uribe
 * ============================================================ */

void imprimirDesglosePermisos(mode_t modo) {
    printf("  Propietario: %c%c%c\n", (modo & S_IRUSR) ? 'r' : '-', (modo & S_IWUSR) ? 'w' : '-', (modo & S_IXUSR) ? 'x' : '-');
    printf("  Grupo:       %c%c%c\n", (modo & S_IRGRP) ? 'r' : '-', (modo & S_IWGRP) ? 'w' : '-', (modo & S_IXGRP) ? 'x' : '-');
    printf("  Otros:       %c%c%c\n", (modo & S_IROTH) ? 'r' : '-', (modo & S_IWOTH) ? 'w' : '-', (modo & S_IXOTH) ? 'x' : '-');
}

int consultarPermisos(const char *ruta) {
    struct stat informacion;
    if (stat(ruta, &informacion) != 0) { perror("Error al consultar permisos con stat"); return -1; }
    printf("\n--- Atributos de '%s' ---\n", ruta);
    printf("Tamano: %ld bytes\n", (long)informacion.st_size);
    printf("UID: %d | GID: %d\n", informacion.st_uid, informacion.st_gid);
    printf("Permisos (octal): %04o\n", informacion.st_mode & 0777);
    imprimirDesglosePermisos(informacion.st_mode);
    return 0;
}

int modificarPermisos(const char *ruta, mode_t nuevos_permisos) {
    if (chmod(ruta, nuevos_permisos) != 0) { perror("Error al modificar permisos con chmod"); return -1; }
    printf("\n[OK] Permisos de '%s' actualizados a %04o.\n", ruta, nuevos_permisos & 0777);
    return 0;
}

int main(void) {
    construir_rutas();
    printf("=== Sistema de Respaldo y Proteccion de Calificaciones ===\n");
    printf("[INFO] Directorio base (fuente): %s\n\n", base_dir);

    if (crearDocumento() != 0) return 1;
    if (generarRespaldo() != 0) return 1;

    if (verificarIntegridad(ARCHIVO_ORIGINAL, ARCHIVO_RESPALDO)) {
        printf("[OK] Verificacion inicial: el respaldo coincide con el original.\n");
    } else { printf("[ERROR] El respaldo no coincide con el original.\n"); return 1; }

    if (simularPerdida() != 0) return 1;
    mostrarContenido(ARCHIVO_ORIGINAL);

    if (restaurarDocumento() != 0) return 1;
    mostrarContenido(ARCHIVO_ORIGINAL);

    if (verificarIntegridad(ARCHIVO_ORIGINAL, ARCHIVO_RESPALDO)) {
        printf("[OK] Verificacion post-restauracion: se recuperaron los 15 registros originales.\n");
    } else { printf("[ERROR] Los registros restaurados no coinciden con el respaldo.\n"); return 1; }

    consultarPermisos(ARCHIVO_ORIGINAL);
    if (modificarPermisos(ARCHIVO_ORIGINAL, 0640) != 0) return 1;
    consultarPermisos(ARCHIVO_ORIGINAL);

    return 0;
}
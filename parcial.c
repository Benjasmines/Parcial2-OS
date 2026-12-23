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

/* 
 * OBTENER DIRECTORIO DEL ARCHIVO FUENTE EN TIEMPO DE COMPILACIÓN
 * AUTOR: Max Coñoman
 */
static char base_dir[PATH_MAX];
__attribute__((constructor))
static void init_base_dir(void) {
    char *path = strdup(__FILE__);
    char *dir = dirname(path);
    strncpy(base_dir, dir, PATH_MAX - 1);
    base_dir[PATH_MAX - 1] = '\0';
    free(path);
}

/* RUTAS - AUTOR: Max Coñoman */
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

/* CREAR DOCUMENTO - AUTOR: Max Coñoman */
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

/* ============================================================
 * SISTEMA DE RESPALDOS - AUTOR: Thomas Innocenti
 * ============================================================ */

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

/* Forward declarations */
extern int verificarIntegridad(const char *, const char *);
extern int simularPerdida(void);
extern int restaurarDocumento(void);
extern int mostrarContenido(const char *);
extern int consultarPermisos(const char *);
extern int modificarPermisos(const char *, mode_t);

int main(void) {
    construir_rutas();
    printf("=== Sistema de Respaldo y Proteccion de Calificaciones ===\n");
    printf("[INFO] Directorio base (fuente): %s\n\n", base_dir);

    if (crearDocumento() != 0) return 1;
    if (generarRespaldo() != 0) return 1;
    printf("[PENDIENTE] Integridad, simulacion, restauracion, permisos\n");
    return 0;
}
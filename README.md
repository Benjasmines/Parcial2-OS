# Sistema de Respaldo y Protección de Calificaciones

## Descripción
Sistema en C para gestión de calificaciones con respaldo automático, verificación de integridad, simulación de pérdida y restauración atómica.

## Funcionalidades por participante

| Participante | Módulo | Funciones |
|--------------|--------|-----------|
| **Max Coñoman** | Inicialización y Datos | `init_base_dir()`, `construir_rutas()`, `crearDocumento()` |
| **Thomas Innocenti** | Respaldos | `crearDirectorioRespaldos()`, `copiarArchivo()`, `generarRespaldo()` |
| **Martin** | Integridad y Restauración | `verificarIntegridad()`, `simularPerdida()`, `restaurarDocumento()`, `mostrarContenido()` |
| **Benjamin Uribe** | Permisos y Main | `imprimirDesglosePermisos()`, `consultarPermisos()`, `modificarPermisos()`, `main()` |

## Compilación y ejecución
```bash
gcc -o parcial parcial.c
./parcial
```

## Flujo del programa
1. Crear documento con 15 registros (Max Coñoman)
2. Generar respaldo en `respaldos/` (Thomas Innocenti)
3. Verificar integridad byte a byte (Martin)
4. Simular pérdida de datos (Martin)
5. Restaurar desde respaldo atómico (Martin)
6. Consultar y modificar permisos a 0640 (Benjamin Uribe)

## Permisos aplicados (0640)
- Propietario: rw-
- Grupo: r--
- Otros: ---
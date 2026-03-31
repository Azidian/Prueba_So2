# Reporte Técnico — AdaptGuard
## Smart Backup Kernel-Space Utility

**Integrantes:** [Nombres del equipo]  
**Fecha:** [Fecha de entrega]  
**Asignatura:** Sistemas Operativos

---

## 1. Descripción del sistema

AdaptGuard es un sistema de respaldo de archivos que opera en dos capas:

**Capa de kernel (sys_smart_copy):** usa syscalls directas (`open`, `read`, `write`, `close`) sin pasar por stdio. Cada llamada genera un context switch ring3→ring0. El buffer se ajusta dinámicamente: 4 KB para archivos medianos (coincide con el tamaño de página del SO y optimiza el uso del page cache), 64 KB para archivos grandes (reduce el número total de syscalls).

**Capa de usuario (user_smart_copy):** usa `fread`/`fwrite` de stdio.h. La librería mantiene un buffer interno de ~8 KB en espacio de usuario. Las lecturas pequeñas se sirven desde ese buffer sin invocar al kernel, eliminando el costo del context switch.

---

## 2. Algoritmo de detección de cambios

Antes de copiar, `choose_strategy()` compara el archivo fuente con el destino usando dos criterios:

| Criterio | Qué detecta |
|----------|-------------|
| **Tamaño** (`st_size`) | Contenido que creció o encogió |
| **mtime** (`st_mtime`) | Modificaciones que no cambian el tamaño |

Solo si alguno de los dos difiere (o el destino no existe) se procede con la copia. De lo contrario se retorna `FLAG_SKIP` y no se transfiere ningún byte.

---

## 3. Política de selección de estrategia

| Tamaño del archivo | Estrategia elegida | Motivo |
|--------------------|--------------------|--------|
| < 1 MB | `user_smart_copy` (stdio) | Buffer interno de FILE* evita context switches |
| 1 MB – 100 MB | `sys_smart_copy` buffer 4 KB | Alineado con página del kernel (page cache) |
| ≥ 100 MB | `sys_smart_copy` buffer 64 KB | Minimiza número total de syscalls |

---

## 4. Por qué fread es más eficiente en archivos pequeños

[Persona 4 — explicar aquí el concepto de context switch y buffering en espacio de usuario con los datos obtenidos de los benchmarks]

---

## 5. Resultados de rendimiento

### 5.1 Tabla comparativa

| Tamaño | Tiempo kernel-space | Tiempo user-space | Más rápido |
|--------|--------------------|--------------------|------------|
| 1 KB   | [llenar con bench_1kb.sh] | [llenar] | [llenar] |
| 1 MB   | [llenar con bench_1mb.sh] | [llenar] | [llenar] |
| 1 GB   | [llenar con bench_1gb.sh] | [llenar] | [llenar] |

### 5.2 Análisis de variabilidad

[Persona 4 — ejecutar cada benchmark al menos 5 veces y calcular promedio y desviación estándar]

---

## 6. Manejo de errores

El sistema maneja los siguientes errores usando `errno`:

| Error | Código errno | Respuesta del sistema |
|-------|-------------|----------------------|
| Archivo fuente no existe | `ENOENT` | Retorna `COPY_ERR_SRC`, registra en syslog |
| Sin permisos de lectura | `EACCES` | Retorna `COPY_ERR_SRC`, registra en syslog |
| Disco lleno | `ENOSPC` | Retorna `COPY_ERR_WRITE`, registra en syslog |
| Sin memoria | — | Retorna `COPY_ERR_MEM`, cierra descriptores |
| Descriptores no cerrados | — | Se cierran en bloque `finally` implícito |

---

## 7. Por qué sys_smart_copy es una "función de sistema"

[Persona 4 — justificar aquí que usa la misma interfaz que las syscalls del kernel: descriptores de archivo enteros, sin abstracción FILE*, manejo explícito de errores con errno, y registro en syslog como lo haría un módulo del kernel]

---

## 8. Conclusiones

[Persona 4 — completar con los resultados reales de los benchmarks]

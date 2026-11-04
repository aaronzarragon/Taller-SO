# Taller N° 1 – Sistemas Operativos

Procesos e Hilos. Creación y Sincronización. El enunciado completo está en `Taller 1 - SO V2.pdf`.

## Contenido

| Archivo | Actividad |
|---|---|
| `lanzar_procesos.bat` | 1.2 – Lanza 3 Bloc de notas, los lista, espera 5 s y los cierra |
| `sync_posix.c` | 2.1 – Ejemplo de sincronización A → B → C con semáforos |
| `taller1_so.c` | 2.2 – Intercambio y suma sincronizada (A → C → B → C) |

## Requisitos

Verificar GCC en la terminal de VS Code:

```powershell
gcc --version
```

Si no se reconoce, extraer w64devkit (enlace de Drive del profesor) y añadirlo al Path:

```powershell
$env:Path += ";C:\w64devkit\bin"
```

## Flujo de trabajo

1. Clonar el repositorio:
   ```powershell
   git clone https://github.com/aaronzarragon/Taller-SO.git
   cd Taller-SO
   ```
2. Crear la rama propia según el hilo asignado:
   ```powershell
   git checkout -b feature/hilo-a   # Integrante 1
   git checkout -b feature/hilo-b   # Integrante 2
   git checkout -b feature/hilo-c   # Integrante 3
   ```
3. Hacer los cambios, commit con un mensaje descriptivo y push:
   ```powershell
   git add .
   git commit -m "Hilo B: agrega nombre del integrante en los mensajes"
   git push -u origin feature/hilo-b
   ```
4. Abrir un Pull Request hacia `main` en GitHub. El Integrante 1 lo revisa e integra.
5. Antes de empezar una tarea nueva, actualizar con `main`:
   ```powershell
   git checkout main
   git pull
   ```

## Compilación

```powershell
gcc sync_posix.c -o sync_posix.exe -lmingw32 -mconsole -pthread
.\sync_posix.exe

gcc taller1_so.c -o taller1_so.exe -lmingw32 -mconsole -pthread
.\taller1_so.exe
```

Los `.exe` generados están en `.gitignore` y no se suben al repositorio.

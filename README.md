# SCP: Pixel Breach — PSP / PPSSPP

Port nativo experimental para PSP. Esta es una **prueba de concepto**, no una conversión completa del juego web original.

## Compilar desde Android usando GitHub Actions

1. Abre la pestaña **Actions** del repositorio.
2. Selecciona **Build SCP Pixel Breach PSP**.
3. Pulsa **Run workflow** y confirma con el botón verde.
4. Espera a que la ejecución termine en verde.
5. Abre esa ejecución y baja hasta **Artifacts**.
6. Descarga `SCP-Pixel-Breach-PSP-EBOOT` (ZIP).
7. Extrae el ZIP. Dentro estará `EBOOT.PBP`.
8. En el almacenamiento Memory Stick de PPSSPP, crea `PSP/GAME/SCPPIXEL/` y copia allí `EBOOT.PBP`.
9. En PPSSPP, abre Juegos y navega a `PSP/GAME/SCPPIXEL`.

## Compilación

El workflow usa PSPDEV en un runner Ubuntu de GitHub Actions. También puede compilarse localmente con PSPDEV instalado:

```sh
make
```

El resultado esperado es `EBOOT.PBP`.

## Contenido actual del prototipo

- Menú inicial y escenario cenital de entrenamiento.
- Movimiento con cruceta.
- Un enemigo de prueba que persigue al jugador.
- Tarjeta de acceso y objetivo de extracción simplificado.
- HUD básico de salud.

## Todavía no incluye

No están portados los 42 roles, los SCP seleccionables, la IA avanzada, el mapa completo del Sitio-19, las facciones, las misiones, el inventario ni los sistemas de la versión HTML. Requieren una adaptación específica a PSP y se incorporarán por etapas.

La versión web original no se modifica con este port.

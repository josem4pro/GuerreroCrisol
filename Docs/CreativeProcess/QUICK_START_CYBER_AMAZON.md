# CYBER AMAZON - Quick Start Guide

**Para**: Usuario Final (José)
**Objetivo**: Iniciar implementación de CYBER AMAZON en 5 minutos

---

## PASO 1: EJECUTAR SCRIPT DE SETUP

```bash
cd /server-rtx/tmp
./setup_cyber_amazon.sh
```

**Qué hace**:
- ✓ Valida proyecto UE5 en `/home/jose/GAMES/GuerreroCrisol/`
- ✓ Crea estructura de directorios en `Content/Characters/CyberAmazon/`
- ✓ Genera 5 archivos README con instrucciones de descarga

**Duración**: 30 segundos

---

## PASO 2: LEER DOCUMENTACIÓN PRINCIPAL

```bash
cat /server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md
# O abrir en editor de texto
gedit /server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md
# O usar VSCode
code /server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md
```

**Contenido**: 6 fases detalladas de implementación (1754 líneas)

**Duración de lectura**: 15-20 minutos (overview)

---

## PASO 3: SEGUIR FASES DE IMPLEMENTACIÓN

### FASE 1: Descargar Assets (30-60 minutos)

**Ubicación de instrucciones**:
```
Content/Characters/CyberAmazon/Meshes/README_DOWNLOAD.md
Content/Characters/CyberAmazon/Animations/README_DOWNLOAD.md
Content/Characters/CyberAmazon/Materials/README_TEXTURES.md
```

**Assets necesarios**:
1. Microsoft Rocketbox (Skeletal Mesh)
2. Mixamo (9 animaciones)
3. Quixel Megascans (texturas PBR)

### FASE 2-6: Implementación en UE5 (4-6 horas)

**Seguir documentación**:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md`

**Secciones**:
- FASE 2: Animation Blueprint
- FASE 3: Materiales PBR
- FASE 4: Blueprint Principal (BP_CyberValkyrie)
- FASE 5: VFX (Niagara)
- FASE 6: Testing

---

## OPCIÓN: IMPLEMENTACIÓN C++

Si prefieres implementar el personaje en C++ en lugar de Blueprint:

```bash
# Copiar archivos a proyecto
cp /server-rtx/tmp/cpp_optional/CyberValkyrie.h /home/jose/GAMES/GuerreroCrisol/Source/GuerreroCrisol/Public/Characters/
cp /server-rtx/tmp/cpp_optional/CyberValkyrie.cpp /home/jose/GAMES/GuerreroCrisol/Source/GuerreroCrisol/Private/Characters/

# Recompilar proyecto
cd /home/jose/GAMES/GuerreroCrisol
/opt/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh \
  GuerreroCrisolEditor Linux Development \
  -Project=/home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject
```

**Ventajas**:
- ✓ Mejor performance
- ✓ Type safety
- ✓ Debugging robusto

**Desventajas**:
- ✗ Requiere compilación
- ✗ Menos visual que Blueprint

---

## ARCHIVOS GENERADOS

### Estructura de Deliverables:

```
/server-rtx/tmp/
├── setup_cyber_amazon.sh           [486 líneas]  - Script de setup automatizado
├── GUERRERA_INTEGRACION_UE5.md     [1754 líneas] - Documentación completa (6 fases)
├── README_DELIVERABLES.md          [504 líneas]  - Resumen ejecutivo
├── QUICK_START_CYBER_AMAZON.md     [Este archivo] - Guía de inicio rápido
└── cpp_optional/
    ├── CyberValkyrie.h             [361 líneas]  - Header C++
    └── CyberValkyrie.cpp           [577 líneas]  - Implementation C++

Total: 3682 líneas de código/documentación
```

### Archivos Generados Automáticamente (por script):

```
/home/jose/GAMES/GuerreroCrisol/Content/Characters/CyberAmazon/
├── Meshes/
│   └── README_DOWNLOAD.md          - Instrucciones Rocketbox
├── Animations/
│   └── README_DOWNLOAD.md          - Instrucciones Mixamo
├── Materials/
│   ├── Masters/
│   ├── Instances/
│   └── README_TEXTURES.md          - Instrucciones Quixel
├── Textures/
│   ├── Armor/
│   ├── Metal/
│   └── Tech/
├── Blueprints/
│   └── README_SETUP.md             - Instrucciones Blueprints
└── VFX/
    └── README_NIAGARA.md           - Instrucciones VFX
```

---

## CONVENCIONES DE NAMING

Todos los assets siguen estándar UE5:

| Tipo | Prefijo | Ejemplo |
|------|---------|---------|
| Skeletal Mesh | `SKM_` | `SKM_CyberAmazon` |
| Animation Sequence | `AS_` | `AS_CyberAmazon_Idle` |
| Animation Blueprint | `ABP_` | `ABP_CyberAmazon` |
| Blueprint Class | `BP_` | `BP_CyberValkyrie` |
| Material | `M_` | `M_CyberAmazon_Master` |
| Material Instance | `MI_` | `MI_CyberAmazon_Armor` |
| Niagara System | `NS_` | `NS_CyberAmazon_WeaponTrail` |

---

## DURACIÓN ESTIMADA

| Fase | Tarea | Duración |
|------|-------|----------|
| 0 | Setup inicial (script) | 5 min |
| 1 | Descarga de assets | 30-60 min |
| 2 | Importación en UE5 | 45 min |
| 3 | Animation Blueprint | 1 hora |
| 4 | Materiales PBR | 45 min |
| 5 | Blueprint Principal | 2-3 horas |
| 6 | VFX Integration | 1 hora |
| 7 | Testing | 1 hora |
| **TOTAL** | **Primera implementación completa** | **6-8 horas** |

---

## RECURSOS

### Documentación Local:
- **Resumen Ejecutivo**: `/server-rtx/tmp/README_DELIVERABLES.md`
- **Documentación Completa**: `/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md`
- **Código C++**: `/server-rtx/tmp/cpp_optional/`

### Documentación Online:
- **UE5 Docs**: https://docs.unrealengine.com/5.3/
- **Enhanced Input**: https://docs.unrealengine.com/5.3/en-US/enhanced-input-in-unreal-engine/
- **Niagara VFX**: https://docs.unrealengine.com/5.3/en-US/niagara-overview-for-unreal-engine/

### Assets:
- **Microsoft Rocketbox**: https://github.com/microsoft/Microsoft-Rocketbox
- **Mixamo**: https://www.mixamo.com/
- **Quixel Bridge**: Integrado en UE5 (Window > Quixel Bridge)

---

## VERIFICACIÓN DE SETUP

Después de ejecutar el script, verificar:

```bash
# Verificar estructura de directorios
ls -la /home/jose/GAMES/GuerreroCrisol/Content/Characters/CyberAmazon/

# Verificar archivos README
cat /home/jose/GAMES/GuerreroCrisol/Content/Characters/CyberAmazon/Meshes/README_DOWNLOAD.md

# Verificar proyecto UE5
ls -la /home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject
```

**Output esperado**:
- ✓ Directorios: Meshes/, Animations/, Materials/, Textures/, Blueprints/, VFX/
- ✓ 5 archivos README con contenido
- ✓ Proyecto UE5 existe

---

## TROUBLESHOOTING RÁPIDO

### Problema: Script falla

**Solución**:
```bash
chmod +x /server-rtx/tmp/setup_cyber_amazon.sh
./setup_cyber_amazon.sh
```

### Problema: Directorio ya existe

**Solución**: El script sobrescribe directorios existentes (seguro).

### Problema: Proyecto UE5 no encontrado

**Solución**: Verificar path en script (línea 17):
```bash
PROJECT_PATH="/home/jose/GAMES/GuerreroCrisol"
```

Modificar si el proyecto está en otra ubicación.

---

## SOPORTE

Para problemas comunes, ver sección **TROUBLESHOOTING** en:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md`

Incluye soluciones para:
- Skeletal Mesh no importa
- Animaciones no reproducen
- Input no funciona
- VFX no aparecen
- Performance bajo

---

## PRÓXIMOS PASOS

1. ✓ Ejecutar script de setup
2. ✓ Leer documentación principal
3. ✓ Descargar assets (Fase 1)
4. ✓ Seguir fases 2-6 en UE5 Editor
5. ✓ Testing y validación
6. ✓ Integrar con TerrarioGameMode
7. ✓ Crear enemigos de prueba
8. ✓ Implementar HUD/UI

---

**¡Todo listo para comenzar la implementación de CYBER AMAZON!**

Buena suerte. 🗡️⚡

# CYBER AMAZON - Documentación de Integración UE5

**Proyecto**: El Crisol del Guerrero
**Personaje**: CYBER AMAZON (Valkyrie Táctica con Tech Cyan)
**Engine**: Unreal Engine 5.3+
**Plataforma Target**: Linux (Ubuntu 22.04+)
**Autor**: Artista Técnico - El Crisol del Guerrero
**Fecha**: 2025-11-14

---

## TABLA DE CONTENIDOS

1. [FASE 1: Descarga e Importación de Assets](#fase-1-descarga-e-importación-de-assets)
2. [FASE 2: Retargeting y Animation Blueprint](#fase-2-retargeting-y-animation-blueprint)
3. [FASE 3: Materiales PBR](#fase-3-materiales-pbr)
4. [FASE 4: Blueprint Principal - BP_CyberValkyrie](#fase-4-blueprint-principal---bp_cybervalkyrie)
5. [FASE 5: VFX Integration](#fase-5-vfx-integration)
6. [FASE 6: Testing y Validación](#fase-6-testing-y-validación)
7. [Troubleshooting](#troubleshooting)

---

## PREREQUISITOS

### Software Requerido
- **Unreal Engine 5.3+** instalado en `/opt/UnrealEngine/`
- **Git** (para clonar Microsoft Rocketbox)
- **Cuenta Adobe** (para Mixamo, gratuita)
- **Cuenta Epic Games** (para Quixel Bridge, gratuita)

### Espacio en Disco
- Microsoft Rocketbox (sparse checkout): ~150 MB
- Mixamo Animations (9 clips): ~50 MB
- Quixel Textures: ~500 MB - 1 GB
- **Total estimado**: ~2 GB

### Tiempo Estimado
- Descarga de assets: 30-60 minutos
- Importación en UE5: 45 minutos
- Setup de Blueprints: 2-3 horas
- Testing y ajustes: 1 hora
- **Total**: 4-6 horas

---

## FASE 1: DESCARGA E IMPORTACIÓN DE ASSETS

### 1.1. Preparación del Entorno

**Ejecutar script de setup**:

```bash
cd /server-rtx/tmp
chmod +x setup_cyber_amazon.sh
./setup_cyber_amazon.sh
```

Este script:
- Valida que el proyecto UE5 existe
- Crea estructura de directorios en `Content/Characters/CyberAmazon/`
- Genera archivos README con instrucciones específicas

**Estructura generada**:
```
Content/Characters/CyberAmazon/
├── Meshes/
│   └── README_DOWNLOAD.md
├── Animations/
│   └── README_DOWNLOAD.md
├── Materials/
│   ├── Masters/
│   └── Instances/
├── Textures/
│   ├── Armor/
│   ├── Metal/
│   └── Tech/
├── Blueprints/
│   └── README_SETUP.md
└── VFX/
    └── README_NIAGARA.md
```

---

### 1.2. Descargar Microsoft Rocketbox (Skeletal Mesh)

**Opción A: Sparse Checkout (Recomendado)**

Descarga solo el asset necesario (~150 MB):

```bash
cd ~/Downloads
git clone --depth 1 --filter=blob:none --sparse https://github.com/microsoft/Microsoft-Rocketbox.git
cd Microsoft-Rocketbox
git sparse-checkout set Assets/Avatars/Adults/Female_Adult_02
```

**Opción B: Clone Completo**

Descarga todo el repositorio (~2.5 GB):

```bash
cd ~/Downloads
git clone https://github.com/microsoft/Microsoft-Rocketbox.git
```

**Archivo necesario**:
- **Path**: `Microsoft-Rocketbox/Assets/Avatars/Adults/Female_Adult_02/Export/Female_Adult_02.fbx`
- **Tamaño**: ~45 MB
- **Características**:
  - Poly count: ~15,000 tris
  - Skeleton: 65 bones (Mixamo-compatible)
  - Texturas: 2K PBR (BaseColor, Normal, ORM)

**Tiempo estimado de descarga**: 5-15 minutos

---

### 1.3. Descargar Animaciones de Mixamo

**Acceso a Mixamo**:

1. Ir a: https://www.mixamo.com/
2. Click "Sign In" (esquina superior derecha)
3. Login con Adobe ID o crear cuenta (gratuito)

**Lista de animaciones necesarias** (9 clips):

| # | Nombre en Mixamo | Búsqueda Sugerida | Nombre de Archivo |
|---|------------------|-------------------|-------------------|
| 1 | Standing Idle | "standing idle" | `CA_Idle.fbx` |
| 2 | Walking | "walking" | `CA_Walk.fbx` |
| 3 | Running | "running" | `CA_Run.fbx` |
| 4 | Sword Slash | "sword slash" | `CA_Attack_Light.fbx` |
| 5 | Sword And Shield Slash | "sword and shield slash" | `CA_Attack_Heavy.fbx` |
| 6 | Blocking | "blocking" | `CA_Block.fbx` |
| 7 | Roll | "rolling" | `CA_Dodge.fbx` |
| 8 | Hit Reaction | "hit reaction" | `CA_Hit.fbx` |
| 9 | Dying | "death" | `CA_Death.fbx` |

**Procedimiento de descarga (repetir para cada animación)**:

1. En Mixamo, usar barra de búsqueda superior
2. Escribir búsqueda sugerida (ej: "sword slash")
3. Click en thumbnail de la animación deseada
4. En panel derecho, verificar preview de animación
5. Click botón **"DOWNLOAD"** (esquina superior derecha)
6. **CONFIGURACIÓN DE EXPORT** (¡IMPORTANTE!):
   ```
   Format: FBX for Unreal (.fbx)
   Skin: Without Skin
   FPS: 30
   Keyframe Reduction: None
   ```
7. Click **"DOWNLOAD"** nuevamente
8. Guardar archivo en `~/Downloads/MixamoAnimations/`
9. Renombrar archivo según tabla arriba (ej: `CA_Attack_Light.fbx`)

**WARNING**: Es crítico seleccionar "Without Skin" para evitar duplicar el mesh. Solo necesitamos las animaciones.

**Tiempo estimado**: 20-30 minutos (incluye búsqueda y descarga de 9 clips)

---

### 1.4. Importar Skeletal Mesh en UE5

**Abrir proyecto UE5**:

```bash
/opt/UnrealEngine/Engine/Binaries/Linux/UnrealEditor /home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject
```

**Procedimiento de importación**:

1. **Navegar en Content Browser**:
   - Click en carpeta `Content`
   - Navegar a: `Characters > CyberAmazon > Meshes`

2. **Importar FBX**:
   - Click derecho en espacio vacío del Content Browser
   - Seleccionar: `Import to /Game/Characters/CyberAmazon/Meshes...`
   - Navegar a: `~/Downloads/Microsoft-Rocketbox/Assets/Avatars/Adults/Female_Adult_02/Export/`
   - Seleccionar: `Female_Adult_02.fbx`
   - Click **"Open"**

3. **FBX Import Options** (ventana emergente):

   **Mesh Tab**:
   ```
   ☑ Skeletal Mesh
   ☐ Import Mesh LODs
   ☑ Import Morph Targets
   ☑ Import Mesh
   Transform:
     - Import Translation: [0, 0, 0]
     - Import Rotation: [0, 0, 0]
     - Import Uniform Scale: 1.0
   ```

   **Skeleton Tab**:
   ```
   Skeleton: Create New > "SKM_CyberAmazon_Skeleton"
   ☑ Import Bone Tracks
   ```

   **Material Tab**:
   ```
   ☑ Import Materials
   ☑ Import Textures
   Material Import Method: Create New Materials
   ```

   **Animation Tab**:
   ```
   ☐ Import Animations (no queremos la T-Pose como animación)
   ```

4. **Click "Import All"**

5. **Resultado esperado**:
   - Asset creado: `SKM_CyberAmazon` (Skeletal Mesh)
   - Asset creado: `SKM_CyberAmazon_Skeleton` (Skeleton)
   - Assets creados: ~5 materiales (M_Female_Adult_02_X)
   - Assets creados: ~8 texturas

**Renombrar assets**:

- Renombrar `Female_Adult_02` → `SKM_CyberAmazon`
- Skeleton ya tiene nombre correcto: `SKM_CyberAmazon_Skeleton`

**Verificación**:
- Doble-click en `SKM_CyberAmazon` para abrir Skeletal Mesh Editor
- Verificar que el mesh se visualiza correctamente
- Verificar en panel "Skeleton Tree" que hay ~65 bones

**Tiempo estimado**: 10 minutos

---

### 1.5. Importar Animaciones de Mixamo

**Procedimiento (repetir para cada uno de los 9 archivos)**:

1. **Navegar en Content Browser**:
   - `Content > Characters > CyberAmazon > Animations`

2. **Importar FBX**:
   - Click derecho en espacio vacío
   - Seleccionar: `Import to /Game/Characters/CyberAmazon/Animations...`
   - Navegar a: `~/Downloads/MixamoAnimations/`
   - Seleccionar archivo (ej: `CA_Idle.fbx`)
   - Click **"Open"**

3. **FBX Import Options**:

   **Mesh Tab**:
   ```
   ☐ Skeletal Mesh (DESMARCADO - solo queremos animación)
   ☐ Import Mesh (DESMARCADO)
   ```

   **Skeleton Tab**:
   ```
   Skeleton: SKM_CyberAmazon_Skeleton (seleccionar el existente)
   ☐ Update Skeleton Reference Pose
   ```

   **Animation Tab**:
   ```
   ☑ Import Animations (MARCADO)
   Animation Name: [dejar default o especificar]
   ☐ Import Custom Attribute
   ☐ Delete Existing Morph Target Curves
   ☐ Remove Redundant Keys
   Animation Length: Exported Time
   ```

4. **Click "Import All"**

5. **Resultado esperado**:
   - Asset creado: `CA_Idle` (Animation Sequence)

6. **Verificar animación**:
   - Doble-click en asset de animación
   - En Animation Editor, click "Play" (barra espaciadora)
   - Verificar que animación reproduce correctamente

**Repetir para las 9 animaciones**.

**Assets finales esperados en `Animations/`**:
```
AS_CyberAmazon_Idle
AS_CyberAmazon_Walk
AS_CyberAmazon_Run
AS_CyberAmazon_Attack_Light
AS_CyberAmazon_Attack_Heavy
AS_CyberAmazon_Block
AS_CyberAmazon_Dodge
AS_CyberAmazon_Hit
AS_CyberAmazon_Death
```

**Renombrar assets**: Agregar prefijo `AS_CyberAmazon_` si no lo tienen.

**Tiempo estimado**: 25 minutos

---

## FASE 2: RETARGETING Y ANIMATION BLUEPRINT

### 2.1. Verificar Compatibilidad de Skeleton

El skeleton de Microsoft Rocketbox es compatible con Mixamo por diseño, por lo que **NO es necesario IK Retargeting** si:
- Los nombres de bones coinciden
- Las animaciones se reproducen correctamente al importar

**Verificación rápida**:

1. Abrir `SKM_CyberAmazon` (doble-click)
2. En Skeletal Mesh Editor, panel "Asset Details" → "Animation"
3. En "Preview Animation", seleccionar `AS_CyberAmazon_Idle`
4. Si la animación se reproduce sin deformaciones → ✓ Compatible

Si hay problemas de compatibilidad, consultar sección [Troubleshooting - Bone Mapping](#bone-mapping-issues).

---

### 2.2. Crear Blend Space (Locomotion)

**Blend Space** permite transiciones suaves entre Idle/Walk/Run basadas en velocidad.

**Crear asset**:

1. Navegar a: `Content > Characters > CyberAmazon > Animations`
2. Click derecho → `Animation > Blend Space`
3. En popup "Pick Skeleton", seleccionar: `SKM_CyberAmazon_Skeleton`
4. Click **"OK"**
5. Nombrar: `BS_CyberAmazon_Locomotion`

**Configurar Blend Space**:

1. Doble-click en `BS_CyberAmazon_Locomotion` para abrir editor

2. **Panel "Axis Settings"** (derecha):
   ```
   Horizontal Axis:
     Name: Speed
     Minimum Axis Value: 0.0
     Maximum Axis Value: 600.0
     Grid Divisions: 4

   Vertical Axis:
     [Desmarcado - solo usamos 1D blend]
   ```

3. **Colocar animaciones en grid** (panel central):
   - Arrastrar `AS_CyberAmazon_Idle` → posición **0.0** (eje horizontal)
   - Arrastrar `AS_CyberAmazon_Walk` → posición **300.0**
   - Arrastrar `AS_CyberAmazon_Run` → posición **600.0**

4. **Verificar preview**:
   - En panel inferior "Preview", mover slider "Speed"
   - Verificar transiciones suaves entre Idle → Walk → Run

5. **Guardar** (Ctrl+S)

**Tiempo estimado**: 10 minutos

---

### 2.3. Crear Animation Blueprint (ABP_CyberAmazon)

El **Animation Blueprint** controla qué animaciones reproducir basándose en estado del personaje.

**Crear asset**:

1. Navegar a: `Content > Characters > CyberAmazon > Blueprints`
2. Click derecho → `Animation > Animation Blueprint`
3. En popup:
   - **Target Skeleton**: `SKM_CyberAmazon_Skeleton`
   - **Parent Class**: `AnimInstance`
4. Click **"OK"**
5. Nombrar: `ABP_CyberAmazon`

**Configurar Animation Blueprint**:

1. **Doble-click en `ABP_CyberAmazon`** para abrir editor

#### 2.3.1. Variables de Animation Blueprint

En panel **"Variables"** (My Blueprint, izquierda), crear:

| Nombre | Tipo | Default | Descripción |
|--------|------|---------|-------------|
| `Speed` | Float | 0.0 | Velocidad del character |
| `bIsInAir` | Boolean | false | Está en el aire (jump/fall) |
| `bIsAttacking` | Boolean | false | Está ejecutando ataque |
| `bIsDead` | Boolean | false | Está muerto |
| `AttackType` | Integer | 0 | Tipo de ataque (0=light, 1=heavy) |

**Para crear variable**:
- Click botón **"+ Variable"** en panel "My Blueprint"
- Nombrar variable
- En panel "Details", cambiar "Variable Type"

#### 2.3.2. Event Graph (Actualizar Variables)

En tab **"Event Graph"**:

1. Nodo **"Event Blueprint Update Animation"** (ya existe):
   - Este evento ejecuta cada frame

2. **Obtener referencia al Pawn**:
   - Arrastrar desde "Event Blueprint Update Animation" → `Try Get Pawn Owner`
   - Conectar "Execute" → "Try Get Pawn Owner"

3. **Cast a Character**:
   - Desde "Return Value" de "Try Get Pawn Owner" → `Cast to Character`
   - Conectar execution pin

4. **Calcular Speed**:
   - Desde "As Character" → `Get Velocity`
   - Desde "Return Value" → `Vector Length`
   - Desde "Return Value" → `Set Speed` (variable creada antes)
   - Conectar execution pins

5. **Verificar si está en el aire**:
   - Desde "As Character" → `Get Character Movement`
   - Desde "Return Value" → `Is Falling`
   - Desde "Return Value" → `Set bIsInAir`
   - Conectar execution pins

**Resultado**: Variables `Speed` y `bIsInAir` se actualizan automáticamente cada frame.

**NOTE**: Las variables `bIsAttacking`, `bIsDead`, `AttackType` serán seteadas por el Blueprint del personaje (BP_CyberValkyrie) via eventos.

#### 2.3.3. Anim Graph (State Machine)

En tab **"Anim Graph"**:

1. **Crear State Machine**:
   - Click derecho en graph → `State Machines > Add New State Machine`
   - Nombrar: `SM_CyberAmazon_Main`
   - Conectar "Output Pose" del State Machine → "Result" (Final Animation Pose)

2. **Doble-click en State Machine** para editar contenido

3. **Crear States**:

   **State: Idle/Walk/Run** (estado default):
   - Click derecho → `Add State`
   - Nombrar: `IdleWalkRun`
   - Marcar como "Start State" (click derecho → "Set as Layer Start State")

   **State: Attack**:
   - Click derecho → `Add State`
   - Nombrar: `Attack`

   **State: Death**:
   - Click derecho → `Add State`
   - Nombrar: `Death`

4. **Conectar States con Transitions**:

   **IdleWalkRun → Attack**:
   - Arrastrar desde `IdleWalkRun` hacia `Attack`
   - Condición: `bIsAttacking == true`

   **Attack → IdleWalkRun**:
   - Arrastrar desde `Attack` hacia `IdleWalkRun`
   - Condición: `bIsAttacking == false`

   **IdleWalkRun → Death**:
   - Arrastrar desde `IdleWalkRun` hacia `Death`
   - Condición: `bIsDead == true`

   **Attack → Death**:
   - Arrastrar desde `Attack` hacia `Death`
   - Condición: `bIsDead == true`

5. **Configurar contenido de cada State**:

   **State: IdleWalkRun** (doble-click para editar):
   - Arrastrar `BS_CyberAmazon_Locomotion` al graph
   - Conectar "Speed" variable → input "Speed" del Blend Space
   - Conectar output → "Result"

   **State: Attack** (doble-click para editar):
   - Crear nodo `Select` (para elegir entre light/heavy attack)
   - Input "Index" → variable `AttackType`
   - Option 0 → `AS_CyberAmazon_Attack_Light`
   - Option 1 → `AS_CyberAmazon_Attack_Heavy`
   - Output → "Result"

   **State: Death** (doble-click para editar):
   - Arrastrar `AS_CyberAmazon_Death` al graph
   - Conectar output → "Result"

6. **Configurar Transition Rules**:

   **Rule: IdleWalkRun → Attack**:
   - Doble-click en flecha de transición
   - En graph, conectar: variable `bIsAttacking` → "Result" (Boolean)

   **Rule: Attack → IdleWalkRun**:
   - Condición: `NOT bIsAttacking` (usar nodo "NOT Boolean")
   - También verificar: animación completada (usar "Time Remaining" de animation)

7. **Compilar y Guardar**:
   - Click botón **"Compile"** (esquina superior izquierda)
   - Verificar que no hay errores
   - Guardar (Ctrl+S)

**Tiempo estimado**: 45 minutos

---

## FASE 3: MATERIALES PBR

### 3.1. Descargar Texturas de Quixel Megascans

**Activar Quixel Bridge en UE5**:

1. En UE5 Editor, menú: `Edit > Plugins`
2. Buscar: "Quixel Bridge"
3. Marcar checkbox "Enabled"
4. Click "Restart Now"

**Abrir Quixel Bridge**:

1. Menú: `Window > Quixel Bridge`
2. Panel lateral se abrirá (puede tardar en cargar)
3. Login con Epic Games Account

**Descargar texturas necesarias**:

| Categoría | Búsqueda en Bridge | Asset ID Sugerido | Uso |
|-----------|-------------------|-------------------|-----|
| Armor | "black tactical armor" | `vdqigcifw` | Armor plates |
| Metal | "brushed steel" | `tjlocedfa` | Tech parts |
| Fabric | "black fabric weave" | `vcfmdd0bw` | Undersuit |

**Procedimiento de descarga (repetir 3 veces)**:

1. En Bridge, escribir búsqueda (ej: "black tactical armor")
2. Filtrar por: "Surfaces" (panel izquierdo)
3. Click en thumbnail del asset deseado
4. Click botón **"Download"**
5. Seleccionar resolución: **4K**
6. Click **"Add to Project"**
7. Seleccionar proyecto: `GuerreroCrisol`
8. Esperar descarga (progress bar en esquina inferior derecha)

**Assets descargados aparecerán en**:
```
Content/Megascans/Surfaces/[AssetName]/
```

**Reorganizar texturas** (opcional pero recomendado):

En Content Browser, **mover** (arrastrar) texturas de Megascans a:
```
Content/Characters/CyberAmazon/Textures/Armor/
Content/Characters/CyberAmazon/Textures/Metal/
Content/Characters/CyberAmazon/Textures/Tech/
```

**Tiempo estimado**: 15 minutos

---

### 3.2. Crear Master Material (M_CyberAmazon_Master)

El **Master Material** define la estructura PBR reutilizable con parámetros expuestos.

**Crear Material**:

1. Navegar a: `Content > Characters > CyberAmazon > Materials > Masters`
2. Click derecho → `Material`
3. Nombrar: `M_CyberAmazon_Master`
4. Doble-click para abrir Material Editor

**Configurar Material Graph**:

#### Input Textures (Texture Parameters)

1. **BaseColor Texture**:
   - Click derecho en graph → `Texture > Texture Sample Parameter 2D`
   - Nombrar: `BaseColorTexture`
   - En panel "Details": Group = "Textures"

2. **Normal Texture**:
   - `Texture Sample Parameter 2D`
   - Nombrar: `NormalTexture`
   - En "Details": Sampler Type = "Normal"

3. **ORM Texture** (Occlusion-Roughness-Metallic packed):
   - `Texture Sample Parameter 2D`
   - Nombrar: `ORMTexture`
   - Group = "Textures"

4. **Emissive Texture**:
   - `Texture Sample Parameter 2D`
   - Nombrar: `EmissiveTexture`
   - Group = "Textures"

#### Scalar/Vector Parameters

5. **Tint Color**:
   - Click derecho → `Vector Parameter`
   - Nombrar: `TintColor`
   - Default Value: (0, 0, 0, 1) - negro
   - Group = "Color"

6. **Metallic Multiplier**:
   - Click derecho → `Scalar Parameter`
   - Nombrar: `MetallicMultiplier`
   - Default Value: 1.0
   - Group = "Properties"

7. **Roughness Multiplier**:
   - Click derecho → `Scalar Parameter`
   - Nombrar: `RoughnessMultiplier`
   - Default Value: 1.0
   - Group = "Properties"

8. **Emissive Color**:
   - `Vector Parameter`
   - Nombrar: `EmissiveColor`
   - Default Value: (0, 1, 1, 1) - cyan (#00FFFF)
   - Group = "Emissive"

9. **Emissive Intensity**:
   - `Scalar Parameter`
   - Nombrar: `EmissiveIntensity`
   - Default Value: 0.0 (deshabilitado por default)
   - Group = "Emissive"

#### Conectar Nodos al Material Output

**Base Color**:
```
BaseColorTexture (RGB) → Multiply → Base Color
                            ↑
                        TintColor (RGB)
```

**Normal**:
```
NormalTexture (RGB) → Normal
```

**Metallic**:
```
ORMTexture (B - Blue channel) → Multiply → Metallic
                                   ↑
                            MetallicMultiplier
```

**Roughness**:
```
ORMTexture (G - Green channel) → Multiply → Roughness
                                    ↑
                             RoughnessMultiplier
```

**Ambient Occlusion**:
```
ORMTexture (R - Red channel) → Ambient Occlusion
```

**Emissive**:
```
EmissiveTexture (RGB) → Multiply → Multiply → Emissive Color
                           ↑          ↑
                    EmissiveColor  EmissiveIntensity
```

**Material Settings** (panel "Details", arriba):
```
Material Domain: Surface
Blend Mode: Opaque
Shading Model: Default Lit
```

10. **Compilar y Guardar**:
    - Click "Apply" (esquina superior izquierda)
    - Guardar (Ctrl+S)

**Tiempo estimado**: 30 minutos

---

### 3.3. Crear Material Instances

Los **Material Instances** heredan de Master Material y solo modifican parámetros.

**Crear 3 Material Instances**:

1. Navegar a: `Content > Characters > CyberAmazon > Materials > Instances`
2. Click derecho en espacio vacío → `Material Instance`
3. En popup "Pick Parent Material", seleccionar: `M_CyberAmazon_Master`
4. Nombrar: `MI_CyberAmazon_Body`

**Repetir para**:
- `MI_CyberAmazon_Armor`
- `MI_CyberAmazon_Tech`

**Configurar MI_CyberAmazon_Body** (skin/undersuit):

1. Doble-click en `MI_CyberAmazon_Body`
2. En panel "Details", expandir "Parameter Groups"
3. Marcar checkboxes para habilitar override:

   ```
   Textures:
     ☑ BaseColorTexture: [seleccionar texture de fabric]
     ☑ NormalTexture: [seleccionar normal map de fabric]
     ☑ ORMTexture: [seleccionar ORM de fabric]

   Color:
     ☑ TintColor: (0.1, 0.1, 0.1) - gris oscuro

   Properties:
     ☑ MetallicMultiplier: 0.1 (bajo metallic)
     ☑ RoughnessMultiplier: 0.8 (alta roughness)

   Emissive:
     [dejar sin marcar - sin emissive]
   ```

4. Guardar (Ctrl+S)

**Configurar MI_CyberAmazon_Armor** (armor plates):

1. Abrir `MI_CyberAmazon_Armor`
2. Configurar parámetros:

   ```
   Textures:
     ☑ BaseColorTexture: [texture de armor]
     ☑ NormalTexture: [normal de armor]
     ☑ ORMTexture: [ORM de armor]

   Color:
     ☑ TintColor: (0, 0, 0) - negro puro

   Properties:
     ☑ MetallicMultiplier: 0.9 (alto metallic)
     ☑ RoughnessMultiplier: 0.4 (media roughness)

   Emissive:
     ☑ EmissiveIntensity: 0.5 (sutil glow)
     ☑ EmissiveColor: (0, 1, 1) - cyan
   ```

**Configurar MI_CyberAmazon_Tech** (tech parts con glow):

1. Abrir `MI_CyberAmazon_Tech`
2. Configurar:

   ```
   Textures:
     ☑ BaseColorTexture: [texture de metal]
     ☑ NormalTexture: [normal de metal]
     ☑ ORMTexture: [ORM de metal]
     ☑ EmissiveTexture: [crear texture cyan simple o usar BaseColor]

   Color:
     ☑ TintColor: (0, 0.2, 0.2) - tinte cyan oscuro

   Properties:
     ☑ MetallicMultiplier: 1.0 (máximo metallic)
     ☑ RoughnessMultiplier: 0.3 (baja roughness - reflectivo)

   Emissive:
     ☑ EmissiveIntensity: 5.0 (glow intenso)
     ☑ EmissiveColor: (0, 1, 1) - cyan brillante
   ```

**Tiempo estimado**: 25 minutos

---

### 3.4. Asignar Material Instances al Skeletal Mesh

**Procedimiento**:

1. Abrir `SKM_CyberAmazon` (doble-click)
2. En Skeletal Mesh Editor, panel "Asset Details" (derecha)
3. Expandir sección: **"Material Slots"**
4. Verás ~5 material slots (importados del FBX):
   - Material Slot 0: Body
   - Material Slot 1: Head
   - Material Slot 2: [etc]

5. **Asignar Material Instances**:
   - Click en dropdown de cada slot
   - Seleccionar Material Instance correspondiente:
     - Slots de cuerpo/cabeza → `MI_CyberAmazon_Body`
     - Slots de armor → `MI_CyberAmazon_Armor`
     - Slots de tech parts → `MI_CyberAmazon_Tech`

6. **Preview en viewport**: Verificar que materiales se ven correctos

7. **Guardar** (Ctrl+S)

**NOTE**: Puede ser necesario re-asignar materiales en el Character Blueprint también (ver Fase 4).

**Tiempo estimado**: 10 minutos

---

## FASE 4: BLUEPRINT PRINCIPAL - BP_CyberValkyrie

### 4.1. Crear Character Blueprint

**Opción A: Heredar de ACharacter (standalone)**

1. Navegar a: `Content > Characters > CyberAmazon > Blueprints`
2. Click derecho → `Blueprint Class`
3. Expandir "All Classes" (abajo del popup)
4. Buscar y seleccionar: `Character`
5. Click **"Select"**
6. Nombrar: `BP_CyberValkyrie`

**Opción B: Heredar de TerrarioPlayerCharacter (integración con CrisolCore)**

Si tienes clase C++ `ATerrarioPlayerCharacter` en CrisolCore:

1. Click derecho → `Blueprint Class`
2. Buscar: `TerrarioPlayerCharacter`
3. Seleccionar y crear
4. Nombrar: `BP_CyberValkyrie`

**Para esta guía, usaremos Opción A (ACharacter)**.

---

### 4.2. Configurar Componentes

**Abrir Blueprint**:
- Doble-click en `BP_CyberValkyrie`

**En tab "Viewport"**:

#### Componente: Mesh (Skeletal Mesh)

1. En panel "Components" (izquierda), seleccionar **"Mesh (CharacterMesh0)"**
2. En panel "Details" (derecha):

   ```
   Mesh:
     Skeletal Mesh Asset: SKM_CyberAmazon
     Anim Class: ABP_CyberAmazon

   Transform:
     Location: (0, 0, -90)  [ajustar para que pies toquen suelo]
     Rotation: (0, 0, -90)  [rotar para que mire forward]
     Scale: (1, 1, 1)

   Collision:
     Collision Presets: CharacterMesh
   ```

#### Componente: CapsuleComponent

1. Seleccionar **"CapsuleComponent"** en panel Components
2. Configurar:

   ```
   Capsule Half Height: 90.0
   Capsule Radius: 40.0
   ```

#### Componente: SpringArm (para cámara)

1. Click **"+ Add"** → `Camera > Spring Arm Component`
2. Nombrar: `CameraBoom`
3. Configurar:

   ```
   Transform:
     Location: (0, 0, 60)  [altura del pivot]
     Rotation: (0, 0, 0)

   Camera Settings:
     Target Arm Length: 300.0
     Socket Offset: (0, 50, 50)  [offset lateral y vertical]
     ☑ Use Pawn Control Rotation
     ☑ Enable Camera Lag
     Camera Lag Speed: 10.0
   ```

#### Componente: Camera

1. En panel Components, **arrastrar** "Add Component" sobre `CameraBoom` (para hacerlo hijo)
2. Agregar: `Camera > Camera Component`
3. Nombrar: `FollowCamera`
4. Configurar:

   ```
   Transform:
     Location: (0, 0, 0)  [relativo a SpringArm]
     Rotation: (0, 0, 0)

   Camera Settings:
     Field of View: 90.0
   ```

**Compilar** (botón "Compile") y verificar en Viewport que el character se ve correcto.

**Tiempo estimado**: 15 minutos

---

### 4.3. Crear Variables

En tab **"Event Graph"**, panel **"Variables"** (My Blueprint):

**Combat Stats** (usar struct FCombatStats si existe en CrisolCore):

| Nombre | Tipo | Default | Category | Descripción |
|--------|------|---------|----------|-------------|
| `CombatStats` | FCombatStats | [ver abajo] | Combat | Stats del personaje |
| `MaxHealth` | Float | 100.0 | Combat | Vida máxima |
| `CurrentHealth` | Float | 100.0 | Combat | Vida actual |
| `AttackPower` | Float | 25.0 | Combat | Daño base |
| `Defense` | Float | 10.0 | Combat | Reducción de daño |

**Movement**:

| Nombre | Tipo | Default | Category |
|--------|------|---------|----------|
| `MovementSpeed` | Float | 600.0 | Movement |
| `SprintMultiplier` | Float | 1.5 | Movement |

**Combat State**:

| Nombre | Tipo | Default | Category |
|--------|------|---------|----------|
| `bIsAttacking` | Boolean | false | Combat State |
| `bIsBlocking` | Boolean | false | Combat State |
| `bIsDodging` | Boolean | false | Combat State |
| `bIsDead` | Boolean | false | Combat State |
| `AttackType` | Integer | 0 | Combat State |

**Cooldowns**:

| Nombre | Tipo | Default | Category |
|--------|------|---------|----------|
| `LightAttackCooldown` | Float | 0.5 | Cooldowns |
| `HeavyAttackCooldown` | Float | 1.0 | Cooldowns |
| `DodgeCooldown` | Float | 1.0 | Cooldowns |
| `LastAttackTime` | Float | 0.0 | Cooldowns |
| `LastDodgeTime` | Float | 0.0 | Cooldowns |

**Para crear variable**:
- Click "+ Variable"
- Nombrar
- En "Details", cambiar "Variable Type"
- Asignar "Category" (agrupa variables)
- Marcar "Instance Editable" si quieres editarla en detalles del actor

**Tiempo estimado**: 15 minutos

---

### 4.4. Setup Enhanced Input

UE5 usa **Enhanced Input System** (no legacy input).

#### Crear Input Actions

1. Navegar a: `Content > Characters > CyberAmazon > Blueprints > Input`
2. Crear carpeta "Input" si no existe

**Crear Input Actions** (repetir 6 veces):

- Click derecho → `Input > Input Action`
- Nombrar según tabla:

| Nombre | Value Type | Descripción |
|--------|------------|-------------|
| `IA_Move` | Axis2D (Vector 2D) | Movimiento WASD |
| `IA_Look` | Axis2D (Vector 2D) | Rotación de cámara |
| `IA_Attack_Light` | Digital (bool) | Ataque ligero |
| `IA_Attack_Heavy` | Digital (bool) | Ataque pesado |
| `IA_Dodge` | Digital (bool) | Esquivar |
| `IA_Block` | Digital (bool) | Bloquear |

**Configurar cada Input Action**:
- Abrir IA (doble-click)
- En "Details", verificar "Value Type" correcto
- Guardar

#### Crear Input Mapping Context

1. Click derecho → `Input > Input Mapping Context`
2. Nombrar: `IMC_CyberAmazon`
3. Doble-click para abrir

**Agregar Mappings**:

En "Mappings" array, click **"+Add"** (repetir 6 veces):

| Input Action | Keyboard | Mouse/Gamepad | Modifiers |
|--------------|----------|---------------|-----------|
| `IA_Move` | W/A/S/D | Left Stick | Swizzle Input Axis (WASD→Vector2D) |
| `IA_Look` | - | Mouse XY | Negate Y (invertir pitch) |
| `IA_Attack_Light` | Left Mouse | Gamepad Right Trigger | - |
| `IA_Attack_Heavy` | Right Mouse | Gamepad Left Trigger | - |
| `IA_Dodge` | Shift | Gamepad Face Button Bottom | - |
| `IA_Block` | Space | Gamepad Face Button Right | - |

**Para configurar cada mapping**:

1. Expandir mapping row
2. Click "+" en "Mappings" sub-array para agregar tecla
3. Click en dropdown "Key" → seleccionar tecla
4. (Opcional) Agregar modifiers (ej: "Swizzle" para WASD)

**Guardar** IMC.

**Tiempo estimado**: 20 minutos

---

### 4.5. Implementar Funciones - Event Graph

En tab **"Event Graph"** de `BP_CyberValkyrie`:

#### Event BeginPlay

**Nodo existente** "Event BeginPlay":

```
Event BeginPlay
  ↓
Set CurrentHealth = MaxHealth
  ↓
Get Player Controller (index 0)
  ↓
Enhanced Input Local Player Subsystem
  ↓
Add Mapping Context
    - Mapping Context: IMC_CyberAmazon
    - Priority: 0
```

**Descripción**: Inicializa stats y activa Input Mapping Context.

#### Input Event: IA_Move

1. Click derecho → `Input > Input Action IA_Move`
2. Seleccionar "Triggered"

**Nodos**:

```
IA_Move (Triggered)
  ↓
Get Action Value (Axis2D)
  ↓
Get Controller
  ↓
Get Control Rotation
  ↓
Break Rotator → Get Yaw
  ↓
Make Rotator (Yaw from above, Pitch=0, Roll=0)
  ↓
Get Forward Vector → Multiply (by Action Value X) → Add Movement Input
                                                        ↑
Get Right Vector → Multiply (by Action Value Y) ───────┘
```

**Descripción**: Mueve el character en dirección de input, relativo a cámara.

#### Input Event: IA_Look

```
IA_Look (Triggered)
  ↓
Get Action Value (Axis2D)
  ↓ (X component)
Add Controller Yaw Input
  ↓ (Y component)
Add Controller Pitch Input
```

**Descripción**: Rota cámara con mouse.

#### Input Event: IA_Attack_Light

```
IA_Attack_Light (Started)
  ↓
Branch: bIsAttacking == false && bIsDead == false
  True ↓
    Get Game Time in Seconds
      ↓
    Branch: (CurrentTime - LastAttackTime) >= LightAttackCooldown
      True ↓
        Set bIsAttacking = true
          ↓
        Set AttackType = 0
          ↓
        Set LastAttackTime = CurrentTime
          ↓
        Call Function: ExecuteAttack (Light)
          ↓
        Delay (0.6 seconds) [duración de animación]
          ↓
        Set bIsAttacking = false
```

**Descripción**: Ejecuta ataque ligero con cooldown.

#### Input Event: IA_Attack_Heavy

Similar a Light Attack, pero:
- `AttackType = 1`
- `HeavyAttackCooldown` (1.0s)
- `Delay (1.2 seconds)` [animación más larga]
- Llama `ExecuteAttack (Heavy)`

#### Input Event: IA_Block

```
IA_Block (Triggered - mientras mantiene presionado)
  ↓
Set bIsBlocking = true
  ↓
Spawn Emitter Attached: NS_CyberAmazon_BlockShield
  ↓
Store reference to VFX in variable: BlockShieldVFX

IA_Block (Completed - al soltar)
  ↓
Set bIsBlocking = false
  ↓
Destroy Component: BlockShieldVFX
```

#### Input Event: IA_Dodge

```
IA_Dodge (Started)
  ↓
Branch: bIsDodging == false && bIsDead == false
  True ↓
    Get Game Time
      ↓
    Branch: (CurrentTime - LastDodgeTime) >= DodgeCooldown
      True ↓
        Set bIsDodging = true
          ↓
        Set LastDodgeTime = CurrentTime
          ↓
        Play Anim Montage: AS_CyberAmazon_Dodge
          ↓
        [Durante dodge: habilitar i-frames - ver función TakeDamage]
          ↓
        Delay (0.8 seconds)
          ↓
        Set bIsDodging = false
```

**Tiempo estimado**: 1 hora

---

### 4.6. Crear Funciones Personalizadas

En panel "My Blueprint", sección "Functions", click **"+ Function"**:

#### Function: ExecuteAttack

**Inputs**:
- `bIsHeavyAttack` (Boolean)

**Logic**:

```
1. Get Attack Power
   - If Heavy: Multiply by 1.5
2. Get Overlapping Actors (Sphere Collision)
   - Radius: 150.0 (rango de ataque)
3. For Each Actor:
   - If Actor implements Damageable interface:
     - Apply Damage (AttackPower)
4. Spawn VFX: NS_CyberAmazon_WeaponTrail
   - Attach to Socket: "weapon_r"
```

#### Function: TakeDamage (Override)

**Override** de función de ACharacter.

**Logic**:

```
1. Branch: bIsDead == true → Return (ya está muerto)
2. Branch: bIsDodging == true → Return (i-frames activos)
3. Calculate Damage:
   - Incoming Damage
   - If bIsBlocking: Multiply by 0.3 (70% reduction)
   - Subtract Defense
   - Result: Final Damage
4. Subtract from CurrentHealth
5. Branch: CurrentHealth <= 0
   True ↓
     Set bIsDead = true
     Call Function: Die()
   False ↓
     Play Anim Montage: AS_CyberAmazon_Hit
```

#### Function: Die

**Logic**:

```
1. Set bIsDead = true
2. Play Anim Montage: AS_CyberAmazon_Death
3. Disable Input
4. Delay (3 seconds)
5. Destroy Actor
   (o implementar respawn logic)
```

**Tiempo estimado**: 45 minutos

---

### 4.7. Comunicar con Animation Blueprint

Las variables `bIsAttacking`, `bIsDead`, etc. deben sincronizarse con ABP.

**En Event Graph de BP_CyberValkyrie**:

#### Event Tick (actualizar variables de animación)

```
Event Tick
  ↓
Get Mesh
  ↓
Get Anim Instance
  ↓
Cast to ABP_CyberAmazon
  ↓
Set Speed = Character Velocity Length
  ↓
Set bIsAttacking = [variable local]
  ↓
Set bIsDead = [variable local]
  ↓
Set AttackType = [variable local]
```

**Alternativamente**: Usar "BlueprintInterface" para comunicación más limpia.

**Compilar, Guardar**.

**Tiempo estimado**: 15 minutos

---

## FASE 5: VFX INTEGRATION

### 5.1. Crear Niagara Systems

#### NS_CyberAmazon_WeaponTrail

**Crear Niagara System**:

1. Navegar a: `Content > Characters > CyberAmazon > VFX`
2. Click derecho → `FX > Niagara System`
3. En popup "New System from Selected Emitters":
   - Click "Create Empty System"
4. Nombrar: `NS_CyberAmazon_WeaponTrail`

**Configurar Niagara System**:

1. Doble-click para abrir editor
2. En panel "System Overview", click **"+"** para agregar emitter
3. Seleccionar template: **"Ribbon"**
4. Nombrar emitter: `WeaponTrailEmitter`

**Configurar Emitter Modules**:

- **Emitter State**:
  ```
  Life Cycle Mode: Self
  Loop Behavior: Once
  ```

- **Spawn Rate**:
  ```
  Spawn Rate: 100.0
  ```

- **Initialize Particle**:
  ```
  Lifetime: 0.2
  Color: (0, 1, 1, 1) - Cyan
  Sprite Size: (10, 10)
  ```

- **Ribbon Width**:
  ```
  Width: 10.0
  ```

- **Color**:
  - Agregar module: "Scale Color"
  - Curve: Alpha fade-out over lifetime (1.0 → 0.0)

- **Add Material**:
  - Material: `M_Radial_Gradient` (built-in UE5)
  - O crear material custom con glow

**Guardar**.

#### NS_CyberAmazon_BlockShield

**Crear**:

1. `FX > Niagara System`
2. Template: "Fountain" (modify)
3. Nombrar: `NS_CyberAmazon_BlockShield`

**Configurar**:

- **Spawn Rate**: 50.0
- **Lifetime**: 0.5
- **Sphere Location**:
  ```
  Sphere Radius: 100.0
  Surface Only: True
  ```
- **Add Velocity**:
  ```
  Velocity Mode: From Point (radial outward)
  Speed: 50.0
  ```
- **Color**: Blue-Cyan gradient (RGB curve)
- **Scale**: 5.0
- **Material**: Emissive glowing sprite

**Guardar**.

#### NS_CyberAmazon_DodgeTrail

**Crear**:

1. Template: "Simple Sprite Burst"
2. Nombrar: `NS_CyberAmazon_DodgeTrail`

**Configurar**:

- **Spawn Rate**: 200.0
- **Lifetime**: 0.15
- **Color**: White → Cyan fade
- **Velocity**: Inherit from character movement
- **Size**: 10.0 → 0.0 (shrink over lifetime)

**Guardar**.

**Tiempo estimado**: 1 hora

---

### 5.2. Implementar AnimNotifies

Los **AnimNotifies** permiten triggear eventos en frames específicos de animaciones.

#### Crear AnimNotify Custom (opcional)

Para mayor control, crear custom AnimNotify:

1. Click derecho en Content Browser → `Blueprint Class`
2. Parent: `AnimNotify`
3. Nombrar: `AN_SpawnWeaponTrail`
4. Implementar función "Received_Notify":
   ```
   Get Owning Actor
     ↓
   Spawn Emitter Attached
     - Emitter Template: NS_CyberAmazon_WeaponTrail
     - Attach to Component: Mesh
     - Socket Name: "weapon_r"
   ```

#### Agregar Notifies a Animaciones

**Para AS_CyberAmazon_Attack_Light**:

1. Abrir `AS_CyberAmazon_Attack_Light` (doble-click)
2. En Animation Editor, timeline inferior
3. Click derecho en **Notify Track** → `Add Notify > [Custom Notify]`
4. Arrastrar notify al frame del "impacto" (momento de hit, ~frame 15-20)
5. Seleccionar: `AN_SpawnWeaponTrail` (o usar "Play Particle Effect")
6. Si usas "Play Particle Effect":
   ```
   Particle System: NS_CyberAmazon_WeaponTrail
   Socket Name: weapon_r
   ```

**Repetir para AS_CyberAmazon_Attack_Heavy**.

**Para AS_CyberAmazon_Dodge**:

1. Abrir animación
2. Agregar notify al inicio del roll (frame ~5)
3. Notify: Spawn `NS_CyberAmazon_DodgeTrail`
4. Attach to root

**Guardar todas las animaciones**.

**Tiempo estimado**: 30 minutos

---

## FASE 6: TESTING Y VALIDACIÓN

### 6.1. Crear Nivel de Testing

**Duplicar nivel existente**:

1. En Content Browser, navegar a: `Content > Levels`
2. Buscar: `L_Terrario` (o nivel principal)
3. Click derecho → `Duplicate`
4. Nombrar: `L_Terrario_Test_CyberAmazon`

**Configurar GameMode**:

1. Abrir nivel `L_Terrario_Test_CyberAmazon` (doble-click)
2. En toolbar superior, `Blueprints > World Settings`
3. En panel "World Settings" (derecha):
   ```
   GameMode Override: [seleccionar GameMode del proyecto]
   Default Pawn Class: BP_CyberValkyrie
   ```

**Colocar BP_CyberValkyrie manualmente** (alternativa):

1. Arrastrar `BP_CyberValkyrie` desde Content Browser al viewport
2. Colocar en posición inicial del nivel
3. En detalles del actor:
   ```
   ☑ Auto Possess Player: Player 0
   ```

**Guardar nivel**.

**Tiempo estimado**: 10 minutos

---

### 6.2. Testing Checklist

**Ejecutar nivel**:

```bash
# Desde terminal
/opt/UnrealEngine/Engine/Binaries/Linux/UnrealEditor /home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject -game
```

O desde Editor:
- Click botón **"Play"** (Alt+P)

**Test Items**:

#### Locomotion
- [ ] **WASD Movement**: Character se mueve en 4 direcciones
- [ ] **Sprint**: [si implementado] Shift aumenta velocidad
- [ ] **Camera Look**: Mouse mueve cámara suavemente
- [ ] **Idle Animation**: Reproduce al quedarse quieto
- [ ] **Walk Animation**: Reproduce al moverse lento
- [ ] **Run Animation**: Reproduce al moverse rápido
- [ ] **Blend Transitions**: Transiciones suaves entre idle/walk/run

#### Combat - Attacks
- [ ] **Light Attack (LMB)**:
  - Animación reproduce correctamente
  - VFX de weapon trail aparece
  - Cooldown respeta (0.5s)
- [ ] **Heavy Attack (RMB)**:
  - Animación reproduce correctamente
  - VFX de weapon trail aparece
  - Cooldown respeta (1.0s)
  - [Opcional] Daño mayor a light attack

#### Combat - Defense
- [ ] **Block (Space)**:
  - Animación/pose de bloqueo
  - VFX de shield aparece
  - VFX desaparece al soltar tecla
  - [Si implementado] Reduce daño recibido
- [ ] **Dodge (Shift)**:
  - Animación de roll reproduce
  - VFX de trail aparece
  - Cooldown respeta (1.0s)
  - [Si implementado] i-frames funcionan

#### Damage/Death
- [ ] **Take Damage**:
  - [Requiere dummy enemy] Hit reaction anima
  - Health reduce correctamente
  - Defense mitiga daño
- [ ] **Death**:
  - Death animation reproduce al llegar a 0 HP
  - Character deshabilitado (no acepta input)

#### VFX
- [ ] **Weapon Trail**: Spawn correcto en ataques
- [ ] **Block Shield**: Spawn/destroy correcto
- [ ] **Dodge Trail**: Aparece durante roll
- [ ] **Performance**: VFX no causa stuttering

#### Performance
- [ ] **FPS**: >60 FPS promedio (usar `stat fps` en consola)
- [ ] **Memory**: Uso razonable (usar `stat memory`)
- [ ] **Draw Calls**: <500 (usar `stat SceneRendering`)

**Comandos de consola útiles**:

Presionar ` (tilde) para abrir consola:

```
stat fps          # Mostrar FPS
stat unit         # Mostrar frame time breakdown
stat SceneRendering   # Draw calls, triangles
stat memory       # Uso de memoria
r.ScreenPercentage 100  # Ajustar resolución interna
```

**Tiempo estimado**: 1 hora

---

### 6.3. Métricas de Performance

**Obtener métricas**:

1. En nivel de test, abrir consola (`)
2. Ejecutar: `stat fps`
3. Moverse por el nivel durante 2-3 minutos
4. Anotar:

**Target Metrics**:

| Métrica | Target | Verificación |
|---------|--------|--------------|
| FPS Promedio | >60 | `stat fps` |
| Frame Time | <16.6ms | `stat unit` |
| Draw Calls | <500 | `stat SceneRendering` |
| Triangles | <500K | `stat SceneRendering` |
| Memory (Character) | <150 MB | `stat memory` |
| Texture Memory | <500 MB | `stat memory` |

**Si performance es deficiente**:

- **Reducir resolución de texturas**: 4K → 2K
- **LODs**: Verificar que Skeletal Mesh tiene LODs
- **VFX**: Reducir particle count de Niagara
- **Material Complexity**: Simplificar Master Material

**Tiempo estimado**: 15 minutos

---

## TROUBLESHOOTING

### Problema: Skeletal Mesh no importa correctamente

**Síntomas**: Mesh aparece invisible, desformado, o con errores en log.

**Soluciones**:

1. **Verificar FBX**:
   - Re-exportar desde Blender/Maya con settings correctos
   - FBX version: 2020 o anterior
   - Axis: Y-up, Z-forward

2. **Reimport**:
   - Click derecho en asset → `Reimport`
   - Verificar import settings

3. **Skeleton Mismatch**:
   - Verificar que skeleton tiene bones correctos
   - Comparar con reference skeleton de Mixamo

---

### Problema: Animaciones no reproducen

**Síntomas**: Character en T-pose, animaciones no se ven.

**Soluciones**:

1. **Verificar Skeleton Assignment**:
   - Abrir Animation Sequence
   - Panel "Asset Details" → "Skeleton"
   - Debe ser `SKM_CyberAmazon_Skeleton`

2. **Animation Blueprint no asignado**:
   - Abrir `BP_CyberValkyrie`
   - Seleccionar "Mesh" component
   - "Anim Class" debe ser `ABP_CyberAmazon`

3. **State Machine incorrecto**:
   - Abrir `ABP_CyberAmazon`
   - Verificar que State Machine está conectado a "Final Pose"
   - Compilar Animation Blueprint

---

### Problema: Bone Mapping Issues

**Síntomas**: Animaciones deforman el mesh incorrectamente.

**Soluciones**:

1. **Usar IK Retargeter**:
   - Crear IK Rig para `SKM_CyberAmazon_Skeleton`
   - Crear IK Retargeter desde Mixamo skeleton
   - Re-importar animaciones usando retargeter

2. **Manual Bone Mapping**:
   - Content Browser → `Animation > Retarget Manager`
   - Mapear bones manualmente

---

### Problema: Input no funciona

**Síntomas**: Teclas no responden, character no se mueve.

**Soluciones**:

1. **Verificar Input Mapping Context**:
   - Event BeginPlay debe agregar `IMC_CyberAmazon`
   - Verificar que "Add Mapping Context" ejecuta correctamente

2. **Auto Possess**:
   - En World Settings o detalles del actor:
   - `Auto Possess Player: Player 0`

3. **Input Mode**:
   - En PlayerController, verificar que input mode es "Game Only"

---

### Problema: VFX no aparecen

**Síntomas**: Niagara Systems no spawn.

**Soluciones**:

1. **Verificar Niagara Plugin**:
   - `Edit > Plugins > Niagara` debe estar habilitado

2. **Spawn Location**:
   - Verificar que socket name existe en skeleton
   - Usar "root" socket como fallback

3. **Niagara System**:
   - Abrir NS asset
   - Verificar que emitter está habilitado (checkbox)
   - Verificar spawn rate >0

---

### Problema: Materiales no se ven

**Síntomas**: Character aparece gris/default material.

**Soluciones**:

1. **Asignar Material Instances**:
   - Abrir `SKM_CyberAmazon`
   - Panel "Material Slots" → asignar MI manualmente

2. **Texturas faltantes**:
   - Verificar que Quixel texturas descargaron correctamente
   - Re-asignar texturas en Material Instances

3. **Material Compilation Error**:
   - Abrir Master Material
   - Verificar que compila sin errores (botón "Apply")

---

### Problema: Performance bajo (<30 FPS)

**Soluciones**:

1. **Reducir texturas**:
   - En Material Instances, cambiar a texturas 2K en lugar de 4K

2. **Deshabilitar features**:
   - Desactivar temporalmente VFX complejos
   - Reducir quality settings en Project Settings

3. **Profiling**:
   - `stat startfile` + `stat stopfile` para generar profile
   - Analizar con Unreal Insights

---

## RECURSOS ADICIONALES

### Documentación Oficial UE5

- **Character Setup**: https://docs.unrealengine.com/5.3/en-US/setting-up-a-character-in-unreal-engine/
- **Animation Blueprint**: https://docs.unrealengine.com/5.3/en-US/animation-blueprints-in-unreal-engine/
- **Enhanced Input**: https://docs.unrealengine.com/5.3/en-US/enhanced-input-in-unreal-engine/
- **Niagara VFX**: https://docs.unrealengine.com/5.3/en-US/creating-visual-effects-in-niagara-for-unreal-engine/

### Tutoriales Video

- **Mixamo to UE5**: Buscar en YouTube "Mixamo Unreal Engine 5 tutorial"
- **Combat System**: "UE5 Combat System Blueprint tutorial"

### Licencias de Assets

- **Microsoft Rocketbox**: MIT License - OK uso comercial
- **Mixamo**: Adobe License - Royalty-free, OK uso comercial
- **Quixel Megascans**: Gratis para proyectos UE - OK uso comercial si distribuyes con UE

---

## PRÓXIMOS PASOS

Una vez completada esta integración:

1. **Crear enemigos de prueba** usando CrisolEnemies module
2. **Implementar damage system** completo con feedback visual
3. **Crear HUD/UI** para mostrar health, stamina
4. **Agregar combat combos** con secuencias de ataques
5. **Implementar inventory system** para equipar armas/armaduras
6. **Optimizar performance** mediante LODs, texture streaming
7. **Agregar audio**: SFX para ataques, pasos, ambiente

---

**FIN DE DOCUMENTACIÓN**

¿Preguntas? Consultar troubleshooting o documentación oficial UE5.

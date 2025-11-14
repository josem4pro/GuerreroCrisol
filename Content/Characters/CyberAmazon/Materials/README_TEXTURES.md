# MATERIALS & TEXTURES - Quixel Megascans

## Acceso a Quixel Bridge

**Requisito**: Epic Games Account (gratuito)
**Integración**: Built-in en UE5
**Licencia**: Gratis para proyectos UE5

## Instalación de Quixel Bridge

1. Abrir Epic Games Launcher
2. Ir a: Unreal Engine > Library > Plugins
3. Buscar: "Quixel Bridge"
4. Click "Install to Engine"
5. Reiniciar Unreal Editor

## Acceso desde UE5

1. Abrir proyecto: GuerreroCrisol.uproject
2. Menú: Window > Quixel Bridge
3. Login con Epic Games Account
4. Bridge abrirá en panel lateral

## Texturas Necesarias

### Categoría 1: Armor (Body Armor)
**Búsqueda en Bridge**: "armor black" o "tactical armor"
**Tipo**: 3D Asset o Surface
**Resolución**: 4K
**Sugerencias**:
- `udkjeehaw` - Black Tactical Vest
- `vdqigcifw` - Military Armor Panel

**Uso**: Material Instance MI_CyberAmazon_Armor

### Categoría 2: Metal (Tech Parts)
**Búsqueda**: "metal steel" o "brushed metal"
**Tipo**: Surface
**Resolución**: 4K
**Sugerencias**:
- `tjlocedfa` - Brushed Steel
- `udrjifhbw` - Industrial Metal

**Uso**: Material Instance MI_CyberAmazon_Tech

### Categoría 3: Fabric (Undersuit)
**Búsqueda**: "fabric black" o "tactical fabric"
**Tipo**: Surface
**Resolución**: 2K
**Sugerencias**:
- `vcfmdd0bw` - Black Fabric Weave

**Uso**: Material Instance MI_CyberAmazon_Body

### Categoría 4: Emissive (Cyan Tech Glow)
**Búsqueda**: "tech panel" o "sci-fi panel"
**Tipo**: 3D Asset
**Resolución**: 2K
**Sugerencias**:
- Buscar assets con emissive maps
- Alternativamente: crear emissive texture manualmente

**Uso**: Material Master - Emissive channel

## Procedimiento de Descarga

1. Buscar asset en Bridge
2. Click en thumbnail del asset
3. Click botón "Download"
4. Seleccionar resolución (4K recomendado)
5. Click "Add to Project"
6. Seleccionar proyecto: GuerreroCrisol
7. Esperar descarga e integración automática
8. Texturas aparecerán en Content Browser bajo:
   `Content/Megascans/Surfaces/[AssetName]/`

## Organización Post-Descarga

Mover assets de Megascans a estructura de CyberAmazon:

```
De: Content/Megascans/Surfaces/[Asset]/
A:  Content/Characters/CyberAmazon/Textures/[Armor|Metal|Tech]/
```

## Próximo Paso

Una vez descargadas las texturas, sigue:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md` - Sección "FASE 3: Materiales PBR"

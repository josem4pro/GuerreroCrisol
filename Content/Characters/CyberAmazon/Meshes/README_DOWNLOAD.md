# MESHES - Microsoft Rocketbox

## Descarga del Asset

**Fuente**: Microsoft Rocketbox (GitHub)
**Licencia**: MIT License
**URL**: https://github.com/microsoft/Microsoft-Rocketbox

### Opción 1: Clone completo (2.5 GB)

```bash
cd ~/Downloads
git clone https://github.com/microsoft/Microsoft-Rocketbox.git
```

### Opción 2: Sparse checkout (recomendado, ~150 MB)

```bash
cd ~/Downloads
git clone --depth 1 --filter=blob:none --sparse https://github.com/microsoft/Microsoft-Rocketbox.git
cd Microsoft-Rocketbox
git sparse-checkout set Assets/Avatars/Adults/Female_Adult_02
```

## Archivo Necesario

**Path**: `Assets/Avatars/Adults/Female_Adult_02/Export/Female_Adult_02.fbx`

**Características**:
- Formato: FBX
- Poly count: ~15K tris
- Rigging: Mixamo-compatible skeleton
- Materiales: Basic PBR setup
- Texturas incluidas: 2K resolution

## Próximo Paso

Una vez descargado, sigue las instrucciones en:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md` - Sección "FASE 1.3: Importar Skeletal Mesh"

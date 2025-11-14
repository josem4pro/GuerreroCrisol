# ANIMATIONS - Mixamo

## Acceso a Mixamo

**URL**: https://www.mixamo.com/
**Requisito**: Adobe ID (registro gratuito)
**Licencia**: Royalty-free para uso comercial y personal

## Animaciones Necesarias (9 clips)

### Locomotion (3 clips)
1. **Idle**
   - Búsqueda: "standing idle"
   - Nombre sugerido: "Idle"

2. **Walk**
   - Búsqueda: "walking"
   - Nombre sugerido: "Walking"

3. **Run**
   - Búsqueda: "running"
   - Nombre sugerido: "Running"

### Combat - Attacks (2 clips)
4. **Light Attack**
   - Búsqueda: "sword slash"
   - Nombre sugerido: "Sword Slash"

5. **Heavy Attack**
   - Búsqueda: "sword and shield slash"
   - Nombre sugerido: "Sword And Shield Slash"

### Combat - Defense (2 clips)
6. **Block**
   - Búsqueda: "blocking"
   - Nombre sugerido: "Blocking"

7. **Dodge**
   - Búsqueda: "rolling"
   - Nombre sugerido: "Roll"

### Damage/Death (2 clips)
8. **Hit Reaction**
   - Búsqueda: "hit reaction"
   - Nombre sugerido: "Hit Reaction"

9. **Death**
   - Búsqueda: "death"
   - Nombre sugerido: "Dying"

## Configuración de Export

**IMPORTANTE**: Usa estos settings para todas las animaciones:

```
Format: FBX (.fbx)
Skin: Without Skin (solo animation)
FPS: 30
Keyframe Reduction: None
```

## Naming Convention

Renombra los archivos descargados según este patrón:

```
CA_Idle.fbx
CA_Walk.fbx
CA_Run.fbx
CA_Attack_Light.fbx
CA_Attack_Heavy.fbx
CA_Block.fbx
CA_Dodge.fbx
CA_Hit.fbx
CA_Death.fbx
```

(CA = Cyber Amazon)

## Procedimiento de Descarga

1. Login en mixamo.com
2. Buscar animación por nombre
3. Click en la animación deseada
4. Click botón "DOWNLOAD"
5. Configurar settings (ver arriba)
6. Click "DOWNLOAD" nuevamente
7. Guardar en `~/Downloads/MixamoAnimations/`
8. Renombrar según convención

## Próximo Paso

Una vez descargadas todas las animaciones, sigue:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md` - Sección "FASE 1.4: Importar Animaciones"

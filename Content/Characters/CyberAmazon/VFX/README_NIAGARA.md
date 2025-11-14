# VFX - Niagara Systems

## Sistemas Niagara a Crear

### 1. NS_CyberAmazon_WeaponTrail
**Tipo**: Niagara System
**Emitter Type**: Ribbon
**Ubicación**: `Content/Characters/CyberAmazon/VFX/NS_CyberAmazon_WeaponTrail`

**Configuración**:
- Spawn Rate: 100/sec
- Lifetime: 0.2s
- Color: Cyan (#00FFFF)
- Glow Intensity: 5.0
- Ribbon Width: 10.0
- Socket Attachment: weapon_r (o equivalente)

**Uso**: AnimNotify en ataques

### 2. NS_CyberAmazon_BlockShield
**Tipo**: Niagara System
**Emitter Type**: Sphere Location
**Ubicación**: `Content/Characters/CyberAmazon/VFX/NS_CyberAmazon_BlockShield`

**Configuración**:
- Spawn Rate: 50/sec
- Lifetime: 0.5s
- Sphere Radius: 100.0
- Color: Blue-Cyan gradient
- Glow: High
- Velocity: Radial outward

**Uso**: Spawn on Block input press

### 3. NS_CyberAmazon_DodgeTrail
**Tipo**: Niagara System
**Emitter Type**: Sprite
**Ubicación**: `Content/Characters/CyberAmazon/VFX/NS_CyberAmazon_DodgeTrail`

**Configuración**:
- Spawn Rate: 200/sec
- Lifetime: 0.15s
- Color: White-Cyan
- Motion Blur: Enabled
- Velocity Inheritance: High

**Uso**: AnimNotify en dodge animation

## Recursos Base

Usar templates de Niagara incluidos en UE5:
- Content > Niagara > DefaultAssets > Emitters
- Duplicar y modificar según specs arriba

## Instrucciones Detalladas

Ver documentación completa en:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md`

Sección relevante:
- FASE 5: VFX Integration

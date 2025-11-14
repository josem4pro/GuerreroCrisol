# BLUEPRINTS - Setup Instructions

## Archivos Blueprint a Crear

### 1. Animation Blueprint: ABP_CyberAmazon
**Tipo**: Animation Blueprint
**Skeleton**: SKM_CyberAmazon_Skeleton
**Ubicación**: `Content/Characters/CyberAmazon/Blueprints/ABP_CyberAmazon`

**Componentes**:
- State Machine: Locomotion
- State Machine: Combat
- Blend Space: BS_CyberAmazon_Locomotion
- Animation variables (ver documentación)

### 2. Character Blueprint: BP_CyberValkyrie
**Tipo**: Blueprint Class
**Parent**: ACharacter (o TerrarioPlayerCharacter)
**Ubicación**: `Content/Characters/CyberAmazon/Blueprints/BP_CyberValkyrie`

**Componentes**:
- Skeletal Mesh Component
- Spring Arm Component
- Camera Component
- Capsule Component

### 3. Input Mapping Context: IMC_CyberAmazon
**Tipo**: Input Mapping Context
**Ubicación**: `Content/Characters/CyberAmazon/Blueprints/Input/IMC_CyberAmazon`

**Input Actions**:
- IA_Move
- IA_Look
- IA_Attack_Light
- IA_Attack_Heavy
- IA_Dodge
- IA_Block

## Instrucciones Detalladas

Ver documentación completa en:
`/server-rtx/tmp/GUERRERA_INTEGRACION_UE5.md`

Secciones relevantes:
- FASE 2: Retargeting y Animation Blueprint
- FASE 4: Blueprint Principal - BP_CyberValkyrie

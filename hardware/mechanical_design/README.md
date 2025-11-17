# Mechanical Design

## Overview
This directory contains the mechanical design files for the RayCatcher solar tracking system.

## Components

### Base Structure
- **Material**: Aluminum or steel frame
- **Dimensions**: 30cm x 30cm base platform
- **Weight capacity**: Up to 2kg (solar panel + mounting)

### Rotation Mechanism
- **Type**: Single-axis rotation (East-West tracking)
- **Range**: 180° (-90° to +90° from vertical)
- **Bearing**: Low-friction rotary bearing or servo horn mount

### Panel Mount
- **Panel size**: Standard small solar panel (varies by implementation)
- **Mounting**: Adjustable brackets for different panel sizes
- **Material**: Lightweight aluminum or 3D-printed ABS/PLA

## Design Files

### CAD Models (To be added)
- `base_platform.stl` - 3D model of base structure
- `panel_mount.stl` - Solar panel mounting bracket
- `rotation_assembly.stl` - Rotating mechanism parts
- `complete_assembly.step` - Full assembly CAD file

### Technical Drawings
- `dimensions.pdf` - Detailed dimensions and tolerances
- `assembly_instructions.pdf` - Step-by-step assembly guide

## Assembly Notes

1. **Base Assembly**
   - Ensure base is level and stable
   - Use anti-vibration pads if needed
   - Secure electronics enclosure to base

2. **Rotation Mount**
   - Align rotation axis perpendicular to base
   - Ensure smooth rotation without binding
   - Use lock-tight on critical fasteners

3. **Panel Installation**
   - Balance panel weight on rotation axis
   - Secure wiring with zip ties
   - Leave slack for rotation movement

## Material List

| Item | Quantity | Specification |
|------|----------|---------------|
| Base plate | 1 | 30cm x 30cm, 3mm thick |
| Vertical support | 1 | 20cm height |
| Rotation shaft | 1 | 10mm diameter, stainless steel |
| Bearings | 2 | 10mm ID, sealed type |
| Panel bracket | 2 | Adjustable L-bracket |
| Fasteners | Various | M3, M4, M5 screws and nuts |

## Safety Considerations
- Ensure stable mounting to prevent tipping
- Use weather-resistant materials for outdoor use
- Ground all metal parts properly
- Ensure no sharp edges

## Future Improvements
- [ ] Add 2-axis tracking (elevation + azimuth)
- [ ] Implement cable management system
- [ ] Design weatherproof enclosure
- [ ] Add wind speed sensor for safety shutdown

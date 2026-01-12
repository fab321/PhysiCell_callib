# PhysiCell Immune Cell Migration Simulation for MDN Paper

## Goal
Run a tumor-immune simulation that produces **actively migrating immune cells** for MDN surrogate validation.

## Quick Setup

### 1. Build the cancer_immune sample project
```bash
cd /home/fabian/Documents/Github/PhysiCell
make reset
make cancer-immune-sample
make
```

### 2. Modify config for faster output (optional)
Edit `config/PhysiCell_settings.xml`:
- `<max_time>` → 2880 (2 days instead of 21)
- `<interval units="min">` → 10 (output every 10 min for finer trajectories)

### 3. Clear old output and run
```bash
rm -rf output/*
./cancer_immune_3D
```

### 4. Extract trajectories
```bash
# From AIAgents directory
python scripts/preprocess_physicell.py /home/fabian/Documents/Github/PhysiCell/output --force

# Optional: filter to immune cells only
python scripts/preprocess_physicell.py /path/to/output --cell-types 1 --force
```

## Key Config Parameters (PhysiCell_settings.xml)

### Immune Cell Motility (ID=1)
```xml
<motility>  
    <speed units="micron/min">1</speed>
    <persistence_time units="min">10</persistence_time>
    <migration_bias units="dimensionless">0.5</migration_bias>
    <options>
        <enabled>true</enabled>
        <chemotaxis>
            <enabled>false</enabled>  <!-- or true for biased walk -->
            <substrate>immunostimulatory factor</substrate>
            <direction>1</direction>
        </chemotaxis>
    </options>
</motility>
```

### Simulation Time
```xml
<overall>
    <max_time units="min">2880</max_time>  <!-- 2 days = enough data -->
</overall>
```

### Output Frequency
```xml
<save>
    <full_data>
        <interval units="min">10</interval>  <!-- Fine temporal resolution -->
        <enable>true</enable>
    </full_data>
</save>
```

## Expected Output
- ~288 time points (2 days × 24 hrs × 6 outputs/hr)
- ~7500 immune cells + cancer cells
- Immune cells: active migration with speed ~1 μm/min
- Cancer cells: mostly stationary (tissue expansion)

## Cell Types
- **ID=0**: Cancer cells (slow/stationary, proliferating)
- **ID=1**: Immune cells (actively migrating, chemotaxis toward tumor)

## Notes
- The default simulation starts immune cells at day 14 (20160 min). Reduce this in the custom code if you want immune cells earlier.
- Run time: ~30 min to 2 hours depending on hardware.

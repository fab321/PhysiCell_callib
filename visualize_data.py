import json
import matplotlib.pyplot as plt
import glob
import os
import numpy as np

# Path to the output directory
output_dir = "output"

# Find all JSON files and sort them by time step
json_files = sorted(glob.glob(os.path.join(output_dir, "cells_*.json")))

if not json_files:
    print("No JSON files found in", output_dir)
    exit()

print(f"Found {len(json_files)} JSON files.")

# Data containers
times = []
tumor_counts = []
immune_counts = []
trajectories = {} # cell_id -> list of (t, x, y, z)

# Parse files
for i, fpath in enumerate(json_files):
    # Only process every 5th file to speed up prototyping if there are many
    # if i % 5 != 0: continue 
    
    with open(fpath, 'r') as f:
        data = json.load(f)
        
    t = data['time']
    times.append(t)
    
    cells = data['cells']
    tumor_c = 0
    immune_c = 0
    
    for cell in cells:
        cid = cell['id']
        ctype = cell['type']
        pos = cell['position']
        
        if ctype == 0:
            tumor_c += 1
        elif ctype == 1:
            immune_c += 1
            
        if cid not in trajectories:
            trajectories[cid] = {'type': ctype, 'path': []}
            
        trajectories[cid]['path'].append([t, pos[0], pos[1], pos[2]])
        
    tumor_counts.append(tumor_c)
    immune_counts.append(immune_c)
    
    print(f"Processed t={t}: Tumor={tumor_c}, Immune={immune_c}")

# Plotting Population Dynamics
plt.figure(figsize=(10, 5))
plt.plot(times, tumor_counts, label='Tumor Cells', color='red')
plt.plot(times, immune_counts, label='Immune Cells', color='blue')
plt.xlabel('Time (min)')
plt.ylabel('Cell Count')
plt.title('Tumor vs Immune Population Dynamics')
plt.legend()
plt.grid(True)
plt.savefig('population_dynamics.png')
print("Saved population_dynamics.png")

# Plotting 2D Trajectories (Sample)
plt.figure(figsize=(10, 10))
# Plot a subset of trajectories to avoid clutter
sample_ids = list(trajectories.keys())[::50] # Plot every 50th cell

for cid in sample_ids:
    data = trajectories[cid]
    path = np.array(data['path']) # [[t, x, y, z], ...]
    color = 'red' if data['type'] == 0 else 'blue'
    alpha = 0.3 if data['type'] == 0 else 0.6
    
    if len(path) > 1:
        plt.plot(path[:, 1], path[:, 2], color=color, alpha=alpha, linewidth=0.5)

plt.xlabel('X (micron)')
plt.ylabel('Y (micron)')
plt.title('Cell Trajectories (Sample)')
plt.axis('equal')
plt.grid(True)
plt.savefig('trajectories_2d.png')
print("Saved trajectories_2d.png")

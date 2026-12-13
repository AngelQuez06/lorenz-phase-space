import pandas as pd
import matplotlib.pyplot as plt

pd.set_option('display.float_format', lambda x: '%.2f' % x) # Truncate 2 decimals

def read_csv() -> pd.DataFrame:
    return pd.read_csv("trajectories.csv")

def get_statistics(df: pd.DataFrame) -> None:
    print(df[['x', 'y', 'z']].describe())

def extract_single_particle(df: pd.DataFrame) -> pd.DataFrame:
    return df[df['id_particle'] == 0]

def extract_particles(df: pd.DataFrame) -> pd.DataFrame:
    return df[df['step'] == 2500]
 

def draw_single_particle(particule_0: pd.DataFrame) -> None:
    x = particule_0['x']
    y = particule_0['y']
    z = particule_0['z']

    fig = plt.figure()
    ax = fig.add_subplot(projection='3d')

    ax.plot(x, y, z, color='crimson', linewidth=2)

    ax.set_xlabel('X Axis')
    ax.set_ylabel('Y Axis')
    ax.set_zlabel('Z Axis')
    ax.set_title('3D Lorenz Attractor Phase Space')

    plt.savefig("assets/single_trajectory.png", dpi=300, bbox_inches="tight")
    plt.show()

def draw_particles(particules: pd.DataFrame) -> None:
    x = particules['x']
    y = particules['y']
    z = particules['z']

    fig = plt.figure()
    ax = fig.add_subplot(projection='3d')

    ax.scatter(x, y, z, s=1, c=z, cmap='plasma', alpha=0.6)

    ax.set_xlabel('X Axis')
    ax.set_ylabel('Y Axis')
    ax.set_zlabel('Z Axis')
    ax.set_title('3D Lorenz Attractor Phase Space')

    plt.savefig("assets/particle_cloud.png", dpi=300, bbox_inches="tight")
    plt.show()


if __name__ == "__main__": 
    df = read_csv()
    print(f"Loaded dataset: {df.shape[0]:,} rows, {df.shape[1]} columns")
    print("-" * 50)
    get_statistics(df)
    print("-" * 50)
    
    plot_mode = input("Enter 'single' to watch single particle trajectory (or just press Enter to watch the entire cloud): ").strip().lower()

    if plot_mode == "single":
        particles = extract_single_particle(df)
        draw_single_particle(particles)
    else:
        particles = extract_particles(df)
        draw_particles(particles)
    
    

    

    
    
    

#include <iostream>
#include <vector>
#include <random>
#include <fstream>

struct Vector3D {
    double x;
    double y;
    double z;

    Vector3D() : x(0.0), y(0.0), z(0.0) {}

    Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
    
    Vector3D operator+(const Vector3D &vector2) const {  // Vectors sum
        return Vector3D(this->x + vector2.x, this->y + vector2.y, this->z + vector2.z);
    }

    Vector3D operator*(const double scalar) const { // Scalar product
        return Vector3D(this->x * scalar, this->y * scalar, this->z * scalar);
    }
};

Vector3D randomVector3D(std::mt19937 &gen, std::normal_distribution<double> &distrib) {
    return Vector3D(distrib(gen), distrib(gen), distrib(gen));
}


// MonteCarlo and Random Particles | Part 1

std::vector<Vector3D> generateParticles(size_t n, const Vector3D &pivot_vector, double mean, double std) {
    std::random_device rd; // Random seed
    std::mt19937 gen(rd()); // PRNG (Pseudo-random number generator)

    std::normal_distribution<double> distrib(mean, std); // Gaussian distribution 
    std::vector<Vector3D> particlesContainer(n);

    for (size_t i = 0; i < n; i++) {
        const Vector3D new_Vector = randomVector3D(gen, distrib);
        particlesContainer[i] = new_Vector + pivot_vector;
    }

    return particlesContainer;
}

// Lorenz Attractor and Runge-Kutta 4 | Part 2
Vector3D lorenzField(const Vector3D &vector) {
    const double sigma = 10.0;
    const double beta = 8.0 / 3.0;
    const double rho = 28.0;

    return Vector3D(sigma * (vector.y - vector.x), vector.x * (rho - vector.z) - vector.y, (vector.x * vector.y) - (beta * vector.z));
}

Vector3D rungeKutta4(double delta_t, const Vector3D &vector) {
    const Vector3D k1 = lorenzField(vector);                               // 50M x 4 = 200M calls
    const Vector3D k2 = lorenzField(vector + (k1 * (delta_t / 2)));
    const Vector3D k3 = lorenzField(vector + (k2 * (delta_t / 2)));
    const Vector3D k4 = lorenzField(vector + (k3 * delta_t));

    const Vector3D new_vector = vector + (k1 + (k2 * 2) + (k3 * 2) + k4) * (delta_t / 6);

    return new_vector;
}

std::ofstream saveData() {
    std::ofstream output_file("trajectories.csv");

    output_file << "step,id_particle,x,y,z\n"; // Headings

    return output_file;

}


int main() {
    // Using 10k particles
    const size_t n = 10000;

    // Initial particle cloud
    const Vector3D pivot_vector(1.0, 1.0, 1.0);

    // Initial mean
    const double mean = 0.0;

    // Defines how tighten or expanded is the particle cloud before chaos
    const double std = 0.001;

    std::vector<Vector3D> particles = generateParticles(n, pivot_vector, mean, std);
    
    const double t_max = 50.0;   // Total steps = 50 / 0.01 = 5k
    const double delta_t = 0.01;

    // Optimization
    const size_t stride = 10;
    const size_t total_steps = static_cast<size_t>(t_max / delta_t); // 5k steps

    std::ofstream output_file = saveData();

    for (size_t step = 0; step < total_steps; step++) {
        if (step % stride == 0) {
            for (size_t i = 0; i < n; i++) {
                output_file << step << ","
                            << i << ","
                            << particles[i].x << ","
                            << particles[i].y << ","
                            << particles[i].z << "\n";
            }
        }

        #pragma omp parallel for
        for (size_t i = 0; i < n; i++) {
            particles[i] = rungeKutta4(delta_t, particles[i]);
        }
    }

    // So 500 * 10k aprox 150MB - 250MB

    output_file.close();
    std::cout << "Exported data successfully to CSV!" << std::endl;
    return 0;
}
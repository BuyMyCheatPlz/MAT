#include <iostream>
#include <Eigen/Dense>

int main() {
    // 创建一个3x3矩阵
    Eigen::Matrix3d mat;
    mat << 1, 2, 3,
           4, 5, 6,
           7, 8, 10;

    std::cout << "Matrix mat:\n" << mat << std::endl;

    // 计算矩阵的逆
    Eigen::Matrix3d inv = mat.inverse();
    std::cout << "\nInverse of mat:\n" << inv << std::endl;

    // 验证 mat * inv = Identity
    Eigen::Matrix3d identity = mat * inv;
    std::cout << "\nmat * inv (should be identity):\n" << identity << std::endl;

    // 特征值和特征向量
    Eigen::EigenSolver<Eigen::Matrix3d> solver(mat);
    std::cout << "\nEigenvalues of mat:\n" << solver.eigenvalues() << std::endl;

    // 向量运算
    Eigen::Vector3d v1(1, 2, 3);
    Eigen::Vector3d v2(4, 5, 6);
    double dotProduct = v1.dot(v2);
    Eigen::Vector3d crossProduct = v1.cross(v2);

    std::cout << "\nVector v1: " << v1.transpose() << std::endl;
    std::cout << "Vector v2: " << v2.transpose() << std::endl;
    std::cout << "Dot product: " << dotProduct << std::endl;
    std::cout << "Cross product: " << crossProduct.transpose() << std::endl;

    return 0;
}

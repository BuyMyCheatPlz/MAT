#ifndef MATRIX3_H
#define MATRIX3_H

#include <iostream>
#include <cmath>

class Matrix3 {
public:
    double m[3][3];

    // 默认构造：单位矩阵
    Matrix3();

    // 用9个值构造
    Matrix3(double a00, double a01, double a02,
            double a10, double a11, double a12,
            double a20, double a21, double a22);

    // 用二维数组构造
    Matrix3(const double data[3][3]);

    // 获取元素
    double& operator()(int row, int col);
    const double& operator()(int row, int col) const;

    // 矩阵加法
    Matrix3 operator+(const Matrix3& other) const;
    Matrix3 operator-(const Matrix3& other) const;

    // 矩阵乘法
    Matrix3 operator*(const Matrix3& other) const;

    // 标量乘法/除法
    Matrix3 operator*(double scalar) const;
    Matrix3 operator/(double scalar) const;

    // 转置
    Matrix3 transpose() const;

    // 行列式
    double determinant() const;

    // 伴随矩阵 (adjugate: 余子式矩阵的转置)
    Matrix3 adjugate() const;

    // 逆矩阵（伴随矩阵法）
    // 返回 true 表示可逆，false 表示不可逆（行列式为0）
    bool inverse(Matrix3& result) const;

    // 打印矩阵
    void print() const;

    // 判断矩阵是否近似相等（用于浮点数比较）
    bool approxEqual(const Matrix3& other, double epsilon = 1e-9) const;
};

#endif // MATRIX3_H

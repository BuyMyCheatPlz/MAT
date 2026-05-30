#include "matrix3.h"
#include <cmath>
#include <iomanip>

// ============ 构造函数 ============

Matrix3::Matrix3() {
    // 初始化为单位矩阵
    m[0][0] = 1.0; m[0][1] = 0.0; m[0][2] = 0.0;
    m[1][0] = 0.0; m[1][1] = 1.0; m[1][2] = 0.0;
    m[2][0] = 0.0; m[2][1] = 0.0; m[2][2] = 1.0;
}

Matrix3::Matrix3(double a00, double a01, double a02,
                 double a10, double a11, double a12,
                 double a20, double a21, double a22) {
    m[0][0] = a00; m[0][1] = a01; m[0][2] = a02;
    m[1][0] = a10; m[1][1] = a11; m[1][2] = a12;
    m[2][0] = a20; m[2][1] = a21; m[2][2] = a22;
}

Matrix3::Matrix3(const double data[3][3]) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            m[i][j] = data[i][j];
}

// ============ 元素访问 ============

double& Matrix3::operator()(int row, int col) {
    return m[row][col];
}

const double& Matrix3::operator()(int row, int col) const {
    return m[row][col];
}

// ============ 矩阵运算 ============

Matrix3 Matrix3::operator+(const Matrix3& other) const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[i][j] + other.m[i][j];
    return result;
}

Matrix3 Matrix3::operator-(const Matrix3& other) const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[i][j] - other.m[i][j];
    return result;
}

Matrix3 Matrix3::operator*(const Matrix3& other) const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            result.m[i][j] = 0.0;
            for (int k = 0; k < 3; ++k)
                result.m[i][j] += m[i][k] * other.m[k][j];
        }
    return result;
}

Matrix3 Matrix3::operator*(double scalar) const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[i][j] * scalar;
    return result;
}

Matrix3 Matrix3::operator/(double scalar) const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[i][j] / scalar;
    return result;
}

// ============ 转置 ============

Matrix3 Matrix3::transpose() const {
    Matrix3 result;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[j][i];
    return result;
}

// ============ 行列式（Sarrus 法则） ============

double Matrix3::determinant() const {
    // det(M) = a(ei−fh) − b(di−fg) + c(dh−eg)
    double a = m[0][0], b = m[0][1], c = m[0][2];
    double d = m[1][0], e = m[1][1], f = m[1][2];
    double g = m[2][0], h = m[2][1], i = m[2][2];

    return a * (e * i - f * h)
         - b * (d * i - f * g)
         + c * (d * h - e * g);
}

// ============ 伴随矩阵 (Adjugate Matrix) ============
// 伴随矩阵 = 余子式矩阵 的转置
// 即: adj(M)[i][j] = C[j][i]，其中 C[j][i] 是 (j,i) 位置的余子式
// 公式: adj(M) = transpose(cofactor(M))
// 对于 3x3 矩阵，伴随矩阵(未转置前)各元素为带符号的二阶子式

Matrix3 Matrix3::adjugate() const {
    double a = m[0][0], b = m[0][1], c = m[0][2];
    double d = m[1][0], e = m[1][1], f = m[1][2];
    double g = m[2][0], h = m[2][1], i = m[2][2];

    // 计算余子式矩阵 (cofactor matrix)
    // C[row][col] = (-1)^(row+col) * det(去掉第row行第col列后的2x2子矩阵)
    
    // C[0][0] = +det([e,f; h,i]) = e*i - f*h
    // C[0][1] = -det([d,f; g,i]) = -(d*i - f*g) = f*g - d*i
    // C[0][2] = +det([d,e; g,h]) = d*h - e*g
    // C[1][0] = -det([b,c; h,i]) = -(b*i - c*h) = c*h - b*i
    // C[1][1] = +det([a,c; g,i]) = a*i - c*g
    // C[1][2] = -det([a,b; g,h]) = -(a*h - b*g) = b*g - a*h
    // C[2][0] = +det([b,c; e,f]) = b*f - c*e
    // C[2][1] = -det([a,c; d,f]) = -(a*f - c*d) = c*d - a*f
    // C[2][2] = +det([a,b; d,e]) = a*e - b*d

    double c00 =  e * i - f * h;
    double c01 = -(d * i - f * g);  // = f*g - d*i
    double c02 =  d * h - e * g;
    double c10 = -(b * i - c * h);  // = c*h - b*i
    double c11 =  a * i - c * g;
    double c12 = -(a * h - b * g);  // = b*g - a*h
    double c20 =  b * f - c * e;
    double c21 = -(a * f - c * d);  // = c*d - a*f
    double c22 =  a * e - b * d;

    // 伴随矩阵 = 余子式矩阵的转置
    // adj(row, col) = C(col, row)
    return Matrix3(
        c00, c10, c20,   // 第0行 = 余子式第0列
        c01, c11, c21,   // 第1行 = 余子式第1列
        c02, c12, c22    // 第2行 = 余子式第2列
    );
}

// ============ 逆矩阵（伴随矩阵法） ============
// inv(M) = adj(M) / det(M)
// 返回 true 表示可逆，false 表示不可逆

bool Matrix3::inverse(Matrix3& result) const {
    double det = determinant();
    
    // 检查行列式是否接近零（考虑浮点误差）
    const double eps = 1e-12;
    if (std::fabs(det) < eps) {
        return false;  // 矩阵不可逆（奇异矩阵）
    }

    result = adjugate() / det;
    return true;
}

// ============ 打印 ============

void Matrix3::print() const {
    for (int i = 0; i < 3; ++i) {
        std::cout << "[ ";
        for (int j = 0; j < 3; ++j) {
            std::cout << std::setw(12) << std::fixed << std::setprecision(6) << m[i][j] << " ";
        }
        std::cout << "]" << std::endl;
    }
}

// ============ 近似相等判断 ============

bool Matrix3::approxEqual(const Matrix3& other, double epsilon) const {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (std::fabs(m[i][j] - other.m[i][j]) > epsilon)
                return false;
    return true;
}

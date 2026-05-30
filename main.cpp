#include <iostream>
#include <cmath>
#include "matrix3.h"

int main() {
    std::cout << "================================================" << std::endl;
    std::cout << "  三阶矩阵求逆测试 —— 伴随矩阵法 (Adjugate Method)" << std::endl;
    std::cout << "================================================" << std::endl;
    std::cout << std::endl;
    std::cout << "公式: inv(A) = adj(A) / det(A)" << std::endl;
    std::cout << "其中 adj(A) = transpose(cofactor(A))" << std::endl;
    std::cout << std::endl;

    int testPassed = 0;
    int testFailed = 0;

    // ========== 测试1：可逆矩阵 ==========
    std::cout << "--- 测试1: 可逆矩阵 ---" << std::endl;
    {
        Matrix3 A(
             2, -1,  0,
            -1,  2, -1,
             0, -1,  2
        );

        std::cout << "矩阵 A:" << std::endl;
        A.print();
        std::cout << "det(A) = " << A.determinant() << std::endl;
        std::cout << std::endl;

        Matrix3 adj = A.adjugate();
        std::cout << "伴随矩阵 adj(A):" << std::endl;
        adj.print();
        std::cout << std::endl;

        Matrix3 invA;
        bool success = A.inverse(invA);
        if (success) {
            std::cout << "逆矩阵 inv(A) = adj(A) / det(A):" << std::endl;
            invA.print();
            std::cout << std::endl;

            // 验证: A * inv(A) 应该等于单位矩阵
            Matrix3 identity = A * invA;
            std::cout << "验证 A * inv(A):" << std::endl;
            identity.print();
            std::cout << std::endl;

            Matrix3 I(1,0,0, 0,1,0, 0,0,1);
            if (identity.approxEqual(I, 1e-9)) {
                std::cout << "✓ 测试1 通过! A * inv(A) ≈ I" << std::endl;
                testPassed++;
            } else {
                std::cout << "✗ 测试1 失败!" << std::endl;
                testFailed++;
            }
        } else {
            std::cout << "✗ 测试1 失败: 矩阵不可逆" << std::endl;
            testFailed++;
        }
    }
    std::cout << std::endl;

    // ========== 测试2：奇异矩阵（不可逆） ==========
    std::cout << "--- 测试2: 奇异矩阵（行列式为0） ---" << std::endl;
    {
        // 第3行 = 第1行 + 第2行，线性相关
        Matrix3 B(
            1, 2, 3,
            4, 5, 6,
            5, 7, 9   // row0 + row1
        );

        std::cout << "矩阵 B:" << std::endl;
        B.print();
        std::cout << "det(B) = " << B.determinant() << std::endl;

        Matrix3 invB;
        bool success = B.inverse(invB);
        if (!success) {
            std::cout << "✓ 测试2 通过! 正确检测到不可逆矩阵" << std::endl;
            testPassed++;
        } else {
            std::cout << "✗ 测试2 失败! 应该检测到不可逆" << std::endl;
            testFailed++;
        }
    }
    std::cout << std::endl;

    // ========== 测试3：随机可逆矩阵 ==========
    std::cout << "--- 测试3: 随机可逆矩阵 ---" << std::endl;
    {
        Matrix3 C(
             3.0,  2.0, -1.0,
            -2.0,  3.0,  2.0,
             1.0, -1.0,  4.0
        );

        std::cout << "矩阵 C:" << std::endl;
        C.print();
        std::cout << "det(C) = " << C.determinant() << std::endl;
        std::cout << std::endl;

        Matrix3 adjC = C.adjugate();
        std::cout << "伴随矩阵 adj(C):" << std::endl;
        adjC.print();
        std::cout << std::endl;

        Matrix3 invC;
        bool success = C.inverse(invC);
        if (success) {
            std::cout << "逆矩阵 inv(C):" << std::endl;
            invC.print();
            std::cout << std::endl;

            Matrix3 check = C * invC;
            Matrix3 I(1,0,0, 0,1,0, 0,0,1);
            if (check.approxEqual(I, 1e-9)) {
                std::cout << "✓ 测试3 通过! C * inv(C) ≈ I" << std::endl;
                testPassed++;
            } else {
                std::cout << "✗ 测试3 失败!" << std::endl;
                testFailed++;
            }
        } else {
            std::cout << "✗ 测试3 失败: 矩阵不可逆" << std::endl;
            testFailed++;
        }
    }
    std::cout << std::endl;

    // ========== 测试4：单位矩阵的逆 ==========
    std::cout << "--- 测试4: 单位矩阵的逆 ---" << std::endl;
    {
        Matrix3 I(1,0,0, 0,1,0, 0,0,1);

        Matrix3 invI;
        I.inverse(invI);

        std::cout << "逆矩阵 inv(I):" << std::endl;
        invI.print();
        std::cout << std::endl;

        if (invI.approxEqual(I, 1e-9)) {
            std::cout << "✓ 测试4 通过! inv(I) = I" << std::endl;
            testPassed++;
        } else {
            std::cout << "✗ 测试4 失败!" << std::endl;
            testFailed++;
        }
    }
    std::cout << std::endl;

    // ========== 测试5：对角矩阵 ==========
    std::cout << "--- 测试5: 对角矩阵 ---" << std::endl;
    {
        Matrix3 D(
            2, 0, 0,
            0, 3, 0,
            0, 0, 4
        );

        std::cout << "矩阵 D:" << std::endl;
        D.print();
        std::cout << "det(D) = " << D.determinant() << std::endl;
        std::cout << std::endl;

        Matrix3 adjD = D.adjugate();
        std::cout << "伴随矩阵 adj(D):" << std::endl;
        adjD.print();
        std::cout << std::endl;

        Matrix3 invD;
        D.inverse(invD);
        std::cout << "逆矩阵 inv(D):" << std::endl;
        invD.print();
        std::cout << std::endl;

        // inv(D) 应该是 diag(1/2, 1/3, 1/4)
        Matrix3 expected(0.5,0,0, 0,1.0/3.0,0, 0,0,0.25);
        Matrix3 check = D * invD;
        Matrix3 I(1,0,0, 0,1,0, 0,0,1);
        if (check.approxEqual(I, 1e-9)) {
            std::cout << "✓ 测试5 通过! D * inv(D) ≈ I" << std::endl;
            testPassed++;
        } else {
            std::cout << "✗ 测试5 失败!" << std::endl;
            testFailed++;
        }
    }
    std::cout << std::endl;

    // ========== 测试总结 ==========
    std::cout << "================================================" << std::endl;
    std::cout << "  测试结果: " << testPassed << " 通过, " << testFailed << " 失败" << std::endl;
    std::cout << "================================================" << std::endl;

    return (testFailed == 0) ? 0 : 1;
}

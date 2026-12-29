# 41243137 Homework 4

## 1. 解題說明

### 問題描述
此作業要求實作一套完整的**稀疏矩陣雙向環狀鏈結串列運算系統**。每個非零元素以一個節點表示，包含 `row`、`col`、`value`、`right`與 `down`五個資料成員；並透過總標頭節點記錄矩陣維度與非零項總數。程式必須實作以下九項功能：
- (a) `operator>>`：讀入矩陣維度與非零三元組並建立內部環狀串列。
- (b) `operator<<`：依列遞增、列內依行遞增的順序輸出稀疏矩陣。
- (c) Copy Constructor：深拷貝現有稀疏矩陣。
- (d) Assignment Operator：檢查自我賦值後深拷貝稀疏矩陣。
- (e) Destructor：將所有節點歸還至 Available-space list。
- (f) `operator+`：計算兩矩陣相加，結果為零的元素不建立節點。
- (g) `operator-`：計算兩矩陣相減，結果為零的元素不建立節點。
- (h) `operator*`：計算兩矩陣相乘。
- (i) `Transpose()`：建立並回傳原矩陣的轉置矩陣。

### 解題策略
1. **資料結構設計**：定義 `MatrixNode` 節點結構，並以動態指標陣列 `rowHeads`、`colHeads` 維護各列與各欄的標頭節點。同一列的非零節點透過 `right` 依 `col` 遞增串成環狀串列；同一欄的非零節點透過 `down` 依 `row` 遞增串成環狀串列。
2. **記憶體管理**：使用靜態指標 `MatrixNode* av` 作為 Available-space list。建立節點時優先呼叫 `GetNode()` 從 `av` 重複利用已釋放節點；物件解構或清除時透過 `RetNode()` 將節點回收至 `av`。

---

## 2. 效能分析

設矩陣維度為 $m \times n$，非零項數量為 $t$：

### 時間複雜度
- `operator>>`：$O(m + n + t)$（依序建立標頭並插入各非零項，最壞情況需走訪同列與同欄）。
- `operator<<`：$O(m + t)$。
- Copy Constructor / `operator=`：$O(m + n + t)$。
- `~Matrix()`：$O(m + n + t)$（逐一將節點回收至 `av`）。
- `operator+` / `operator-`：$O(m + n + t_1 + t_2)$。
- `operator*`：$O(m \cdot p + \text{非零項配對次數})$。
- `Transpose()`：$O(m + n + t)$。

### 空間複雜度
- 此表示法僅需儲存總標頭、$m$ 個列標頭、$n$ 個欄標頭與 $t$ 個非零項節點，空間複雜度為 $O(m + n + t)$。相較於二維陣列所需的 $O(m \cdot n)$，在稀疏矩陣下可大幅節省記憶體。

---

## 3. 測試與驗證

使用課本 Figure 4.25 的 $5 \times 4$ 稀疏矩陣（共 6 個非零項）進行編譯與測試：

```shell
$ g++ main.cpp -std=c++17 -o main.exe
$ .\main.exe
5 4 6
0 0 2
1 0 4
1 3 3
3 0 8
3 3 1
4 2 6

[A]
Matrix 5 x 4 (nonzero terms: 6)
(0, 0, 2)
(1, 0, 4)
(1, 3, 3)
(3, 0, 8)
(3, 3, 1)
(4, 2, 6)

[C = Copy of A]
Matrix 5 x 4 (nonzero terms: 6)
(0, 0, 2)
(1, 0, 4)
(1, 3, 3)
(3, 0, 8)
(3, 3, 1)
(4, 2, 6)

[D = Assigned from A]
Matrix 5 x 4 (nonzero terms: 6)
(0, 0, 2)
(1, 0, 4)
(1, 3, 3)
(3, 0, 8)
(3, 3, 1)
(4, 2, 6)

[A^T (Transpose)]
Matrix 4 x 5 (nonzero terms: 6)
(0, 0, 2)
(0, 1, 4)
(0, 3, 8)
(2, 4, 6)
(3, 1, 3)
(3, 3, 1)

[A + A]
Matrix 5 x 4 (nonzero terms: 6)
(0, 0, 4)
(1, 0, 8)
(1, 3, 6)
(3, 0, 16)
(3, 3, 2)
(4, 2, 12)

[A - A]
Matrix 5 x 4 (nonzero terms: 0)

[A * A^T]
Matrix 5 x 5 (nonzero terms: 10)
(0, 0, 4)
(0, 1, 8)
(0, 3, 16)
(1, 0, 8)
(1, 1, 25)
(1, 3, 35)
(3, 0, 16)
(3, 1, 35)
(3, 3, 65)
(4, 4, 36)
```

---

## 4. 申論及開發報告

1. **選用雙向環狀鏈結串列的原因**：稀疏矩陣大多數元素為 0，若使用二維陣列會浪費大量記憶體與走訪時間。透過 `right` 與 `down` 兩條環狀串列，加減法時可沿列環平行走訪，乘法時可搭配左矩陣列環與右矩陣欄環快速跳過零元素，兼顧空間效率與運算便利性。
2. **Available-space list的效益**：解構或清除矩陣時，不直接頻繁呼叫系統 `delete`，而是將節點串接回靜態 `av` 串列供後續 `GetNode()` 重複利用，能降低動態記憶體配置開銷。
3. **開發中遇到的問題與解法**：
   - 原本在 `operator=` 的題目簽名結尾帶有 `const`，但賦值運算子必須修改 `*this` 的成員指標，因此調整為移除尾端 `const` 的標準寫法以順利編譯。
   - 為符合課程上學期限用標頭檔規範，將原本的 `<vector>` 改以 `MatrixNode**` 動態指標陣列管理，並移除 `<stdexcept>`。

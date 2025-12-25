#include <ctime>
#include <iomanip>
#include <iostream>

using namespace std;

const int INF = 1000000000;

struct DOPNode {
  int key;
  int number;
  int height;  // Добавляем поле для высоты вершины
  DOPNode* left;
  DOPNode* right;

  DOPNode(int k)
      : key(k), number(0), height(0), left(nullptr), right(nullptr) {}
};

// Функция для вычисления высот вершин
void calculateHeights(DOPNode* root, int currentHeight = 0) {
  if (root == nullptr) return;

  root->height = currentHeight;
  calculateHeights(root->left, currentHeight + 1);
  calculateHeights(root->right, currentHeight + 1);
}

// Функция для вычисления средневзвешенной высоты дерева
double calculateWeightedHeight(DOPNode* root, int weights[]) {
  if (root == nullptr) return 0;

  double weightedSum = 0;
  // Вспомогательная функция для обхода дерева
  DOPNode* stack[1000];
  int top = -1;
  DOPNode* current = root;

  while (current != nullptr || top >= 0) {
    while (current != nullptr) {
      stack[++top] = current;
      current = current->left;
    }
    current = stack[top--];

    // Вычисляем вклад текущей вершины: вес * высота+1
    weightedSum += weights[current->key] * (current->height + 1);

    current = current->right;
  }

  return weightedSum;
}

// ПРОСТОЙ И ГАРАНТИРОВАННО РАБОТАЮЩИЙ АЛГОРИТМ
void buildOptimalBST(int n, int weights[], int** cost, int** root) {
  // Инициализация матрицы сумм весов
  int sum[n + 1][n + 1];
  for (int i = 0; i <= n; i++) {
    for (int j = 0; j <= n; j++) {
      sum[i][j] = 0;
      if (i == j) {
        cost[i][j] = 0;
        root[i][j] = 0;
      } else {
        cost[i][j] = INF;
      }
    }
  }

  // Вычисление сумм весов
  for (int i = 0; i <= n; i++) {
    for (int j = i + 1; j <= n; j++) {
      sum[i][j] = sum[i][j - 1] + weights[j];
    }
  }

  // Поддеревья из одного элемента
  for (int i = 0; i < n; i++) {
    cost[i][i + 1] = weights[i + 1];
    root[i][i + 1] = i + 1;
  }

  // Поддеревья большей длины
  for (int len = 2; len <= n; len++) {
    for (int i = 0; i <= n - len; i++) {
      int j = i + len;

      for (int k = i + 1; k <= j; k++) {
        int current_cost = cost[i][k - 1] + cost[k][j] + sum[i][j];
        if (current_cost < cost[i][j]) {
          cost[i][j] = current_cost;
          root[i][j] = k;
        }
      }
    }
  }
}

// INORDER ОБХОДЫ
void inorderTraversalKeys(DOPNode* root) {
  if (root == nullptr) return;
  inorderTraversalKeys(root->left);
  cout << root->key << " ";
  inorderTraversalKeys(root->right);
}

void inorderTraversalNumbers(DOPNode* root) {
  if (root == nullptr) return;
  inorderTraversalNumbers(root->left);
  cout << root->number << " ";
  inorderTraversalNumbers(root->right);
}

// ПРОСТОЕ ПОСТРОЕНИЕ ДЕРЕВА
DOPNode* buildTree(int** root, int keys[], int i, int j, int& counter) {
  if (i >= j) return nullptr;

  int k = root[i][j];
  DOPNode* node = new DOPNode(keys[k]);
  node->number = ++counter;

  node->left = buildTree(root, keys, i, k - 1, counter);
  node->right = buildTree(root, keys, k, j, counter);

  return node;
}

// ПРОСТОЙ ВЫВОД ДЕРЕВА ПО УРОВНЯМ
void printTreeLevels(DOPNode* root) {
  if (!root) {
    cout << "Tree is empty!" << endl;
    return;
  }

  DOPNode* queue[1000];
  int front = 0, rear = 0;
  queue[rear++] = root;

  int level = 1;
  cout << "Tree levels:" << endl;

  while (front < rear && level <= 11) {
    int levelSize = rear - front;
    cout << "Level " << level << ": ";

    for (int i = 0; i < levelSize; i++) {
      DOPNode* node = queue[front++];
      cout << node->key << "(" << node->number << ",h:" << node->height << ") ";

      if (node->left) queue[rear++] = node->left;
      if (node->right) queue[rear++] = node->right;
    }
    cout << endl;
    level++;
  }

  if (front < rear) {
    cout << "... and " << (rear - front) << " more nodes on next levels"
         << endl;
  }
}

void freeTree(DOPNode* root) {
  if (root == nullptr) return;
  freeTree(root->left);
  freeTree(root->right);
  delete root;
}

int randomInt(int min, int max) { return min + (rand() % (max - min + 1)); }

void printSimpleTable(int size, int totalWeight, int treeHeight,
                      double weightedAverageHeight) {
  cout << "\nn=100";
  cout << "│" << "Размер" << "│" << "контр сумма" << "│" << "высота" << "│"
       << "средневзв.высота" << "│" << endl;
  cout << "ДОП│" << setw(14) << size << "│" << setw(16) << totalWeight << "│"
       << setw(10) << treeHeight << "│" << setw(24) << fixed << setprecision(2)
       << weightedAverageHeight << "│" << endl;
}

// Функция для вычисления высоты дерева
int calculateTreeHeight(DOPNode* root) {
  if (!root) return 0;

  DOPNode* queue[1000];
  int front = 0, rear = 0;
  queue[rear++] = root;
  int height = 0;

  while (front < rear) {
    int levelSize = rear - front;
    height++;
    for (int i = 0; i < levelSize; i++) {
      DOPNode* node = queue[front++];
      if (node->left) queue[rear++] = node->left;
      if (node->right) queue[rear++] = node->right;
    }
  }
  return height;
}

// Функция для вывода обхода по ключам в нужном формате
void printInorderKeys(DOPNode* root) {
  cout << "ОБХОД ПО КЛЮЧАМ INORDER: ";
  inorderTraversalKeys(root);
  cout << endl;
}

// Функция для вывода обхода по номерам вершин в нужном формате
void printInorderNumbers(DOPNode* root) {
  cout << "ОБХОД ПО ВЕРШИНАМ INORDER: ";
  inorderTraversalNumbers(root);
  cout << endl;
}

int main() {
  srand(time(0));

  const int SIZE = 100;

  int keys[SIZE + 1];
  int weights[SIZE + 1];

  for (int i = 1; i <= SIZE; i++) {
    keys[i] = i;
    weights[i] = randomInt(1, 100);
  }

  cout << "=== DOP OPTIMAL BINARY SEARCH TREE ===" << endl;
  cout << "Testing with " << SIZE << " elements" << endl;

  // Вычисляем общий вес для проверки
  int totalWeight = 0;
  for (int i = 1; i <= SIZE; i++) {
    totalWeight += weights[i];
  }
  cout << "Total weight AW[0," << SIZE << "]: " << totalWeight << endl;

  // СОЗДАЕМ МАТРИЦЫ
  int** cost = new int*[SIZE + 1];
  int** root = new int*[SIZE + 1];
  for (int i = 0; i <= SIZE; i++) {
    cost[i] = new int[SIZE + 1];
    root[i] = new int[SIZE + 1];
  }

  cout << "Building optimal BST..." << endl;
  buildOptimalBST(SIZE, weights, cost, root);
  cout << "Build successful!" << endl;

  cout << "Optimal cost AP[0," << SIZE << "]: " << cost[0][SIZE] << endl;

  // ВЫЧИСЛЯЕМ ОТНОШЕНИЕ ИЗ МАТРИЦ
  double matrixRatio = (double)cost[0][SIZE] / totalWeight;
  cout << "AP[0,n] / AW[0,n] from matrices: " << matrixRatio << endl;

  cout << "Building tree structure..." << endl;
  int counter = 0;
  DOPNode* tree = buildTree(root, keys, 0, SIZE, counter);
  cout << "Tree built successfully! Total nodes: " << counter << endl;

  // ВЫЧИСЛЯЕМ ВЫСОТЫ ВЕРШИН
  calculateHeights(tree);

  // ВЫЧИСЛЯЕМ СРЕДНЕВЗВЕШЕННУЮ ВЫСОТУ
  double weightedHeight = calculateWeightedHeight(tree, weights);
  double treeRatio = weightedHeight / totalWeight;

  cout << "\n=== VERIFICATION RESULTS ===" << endl;
  cout << "Total weighted height P = Σ(W_i * h_i): " << weightedHeight << endl;
  cout << "Average weighted height from tree (P / AW[0,n]): " << treeRatio
       << endl;
  cout << "Ratio from matrices (AP[0,n] / AW[0,n]): " << matrixRatio << endl;
  cout << "Difference: " << abs(matrixRatio - treeRatio) << endl;

  if (abs(matrixRatio - treeRatio) < 0.0001) {
    cout << "VERIFICATION SUCCESSFUL! Values match." << endl;
  } else {
    cout << "ERIFICATION FAILED! Values don't match." << endl;
  }

  cout << "\n=== TREE STRUCTURE (with heights) ===" << endl;
  printTreeLevels(tree);
  cout << "\n=== ОБХОДЫ ДЕРЕВА ===" << endl;
  printInorderKeys(tree);
  printInorderNumbers(tree);
  cout << endl;

  int treeHeight = calculateTreeHeight(tree);
  printSimpleTable(SIZE, totalWeight, treeHeight, treeRatio);

  // ОЧИСТКА ПАМЯТИ
  for (int i = 0; i <= SIZE; i++) {
    delete[] cost[i];
    delete[] root[i];
  }
  delete[] cost;
  delete[] root;
  freeTree(tree);

  cout << "\nProgram completed successfully!" << endl;
  return 0;
}
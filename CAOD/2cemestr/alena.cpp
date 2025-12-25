#include <ctime>
#include <iomanip>
#include <iostream>

using namespace std;

// Глобальные переменные для ДБД
bool VR = false;  // вертикальный рост
bool HR = false;  // горизонтальный рост

// Структура узла ДБД (двоичного Б-дерева)
struct DBDNode {
  int key;
  int bal;  // показатель баланса (0 или 1)
  int number;
  DBDNode* left;
  DBDNode* right;
  DBDNode(int k) : key(k), bal(0), number(0), left(nullptr), right(nullptr) {}
};

// Структура узла АВЛ дерева
struct AVLNode {
  int key;
  int bal;
  int number;
  AVLNode* left;
  AVLNode* right;
  AVLNode(int k) : key(k), bal(0), number(0), left(nullptr), right(nullptr) {}
};

// Структура для динамического массива
struct IntArray {
  int* data;
  int size;
  int capacity;
};

// Структура для очереди на основе связанного списка
struct QueueNode {
  DBDNode* dbdNode;
  AVLNode* avlNode;
  QueueNode* next;
};

struct Queue {
  QueueNode* front;
  QueueNode* rear;
  int size;
};

// Функция добавления вершины в ДБД
DBDNode* insertDBD(int D, DBDNode*& p) {
  if (p == nullptr) {
    p = new DBDNode(D);
    VR = true;
    return p;
  }

  if (D < p->key) {
    insertDBD(D, p->left);
    if (VR) {
      if (p->bal == 0) {
        DBDNode* q = p->left;
        p->left = q->right;
        q->right = p;
        p = q;
        q->bal = 1;
        VR = false;
        HR = true;
      } else {
        p->bal = 0;
        VR = true;
        HR = false;
      }
    } else {
      HR = false;
    }
  } else if (D > p->key) {
    insertDBD(D, p->right);
    if (VR) {
      p->bal = 1;
      HR = true;
      VR = false;
    } else {
      if (HR) {
        if (p->bal == 1) {
          DBDNode* q = p->right;
          p->bal = 0;
          q->bal = 0;
          p->right = q->left;
          q->left = p;
          p = q;
          VR = true;
          HR = false;
        } else {
          HR = false;
        }
      }
    }
  }
  return p;
}

// Функция-обертка для вставки в ДБД
DBDNode* insertDBDWrapper(DBDNode* root, int value) {
  VR = false;
  HR = false;
  return insertDBD(value, root);
}

// AVL-функции

// LL-поворот (правый поворот вокруг p)
void rotateLL(AVLNode*& p) {
  AVLNode* q = p->left;
  p->bal = 0;
  q->bal = 0;
  p->left = q->right;
  q->right = p;
  p = q;
}

// LR-поворот (сначала левый у q, затем правый у p)
void rotateLR(AVLNode*& p) {
  AVLNode* q = p->left;
  AVLNode* r = q->right;
  if (r->bal < 0)
    p->bal = 1;
  else
    p->bal = 0;

  if (r->bal > 0)
    q->bal = -1;
  else
    q->bal = 0;

  r->bal = 0;

  q->right = r->left;
  p->left = r->right;
  r->left = q;
  r->right = p;
  p = r;
}

// симметричные для правой стороны
void rotateRR(AVLNode*& p) {
  AVLNode* q = p->right;
  p->bal = 0;
  q->bal = 0;
  p->right = q->left;
  q->left = p;
  p = q;
}

void rotateRL(AVLNode*& p) {
  AVLNode* q = p->right;
  AVLNode* r = q->left;
  if (r->bal > 0)
    p->bal = -1;
  else
    p->bal = 0;

  if (r->bal < 0)
    q->bal = 1;
  else
    q->bal = 0;

  r->bal = 0;

  q->left = r->right;
  p->right = r->left;
  r->right = q;
  r->left = p;
  p = r;
}

// Вставка AVL в стиле псевдокода
void avlInsert(int D, AVLNode*& p, bool& grew) {
  if (p == nullptr) {
    p = new AVLNode(D);
    grew = true;
    return;
  }

  if (D == p->key) {
    grew = false;
    return;
  }

  if (D < p->key) {
    avlInsert(D, p->left, grew);
    if (grew) {
      if (p->bal > 0) {
        p->bal = 0;
        grew = false;
      } else if (p->bal == 0) {
        p->bal = -1;
        grew = true;
      } else {
        if (p->left->bal < 0) {
          rotateLL(p);
          grew = false;
        } else {
          rotateLR(p);
          grew = false;
        }
      }
    }
  } else {
    avlInsert(D, p->right, grew);
    if (grew) {
      if (p->bal < 0) {
        p->bal = 0;
        grew = false;
      } else if (p->bal == 0) {
        p->bal = 1;
        grew = true;
      } else {
        if (p->right->bal > 0) {
          rotateRR(p);
          grew = false;
        } else {
          rotateRL(p);
          grew = false;
        }
      }
    }
  }
}

// Функция-обертка для вставки в AVL дерево
AVLNode* insertAVL(AVLNode* root, int value) {
  bool grew = false;
  avlInsert(value, root, grew);
  return root;
}

// Создание очереди
Queue createQueue() {
  Queue q;
  q.front = nullptr;
  q.rear = nullptr;
  q.size = 0;
  return q;
}

// Добавление DBDNode в очередь
void enqueue(Queue& q, DBDNode* dbdNode) {
  QueueNode* newNode = new QueueNode;
  newNode->dbdNode = dbdNode;
  newNode->avlNode = nullptr;
  newNode->next = nullptr;

  if (q.rear == nullptr) {
    q.front = q.rear = newNode;
  } else {
    q.rear->next = newNode;
    q.rear = newNode;
  }
  q.size++;
}

// Добавление AVLNode в очередь
void enqueue(Queue& q, AVLNode* avlNode) {
  QueueNode* newNode = new QueueNode;
  newNode->dbdNode = nullptr;
  newNode->avlNode = avlNode;
  newNode->next = nullptr;

  if (q.rear == nullptr) {
    q.front = q.rear = newNode;
  } else {
    q.rear->next = newNode;
    q.rear = newNode;
  }
  q.size++;
}

// Удаление элемента из очереди (возвращает DBDNode)
DBDNode* dequeueDBDNode(Queue& q) {
  if (q.front == nullptr) {
    return nullptr;
  }

  QueueNode* temp = q.front;
  DBDNode* dbdNode = temp->dbdNode;
  q.front = q.front->next;

  if (q.front == nullptr) {
    q.rear = nullptr;
  }

  delete temp;
  q.size--;
  return dbdNode;
}

// Удаление элемента из очереди (возвращает AVLNode)
AVLNode* dequeueAVLNode(Queue& q) {
  if (q.front == nullptr) {
    return nullptr;
  }

  QueueNode* temp = q.front;
  AVLNode* avlNode = temp->avlNode;
  q.front = q.front->next;

  if (q.front == nullptr) {
    q.rear = nullptr;
  }

  delete temp;
  q.size--;
  return avlNode;
}

// Проверка пустоты очереди
bool isQueueEmpty(Queue& q) { return q.front == nullptr; }

// Очистка очереди
void clearQueue(Queue& q) {
  while (!isQueueEmpty(q)) {
    dequeueDBDNode(q);
  }
}

// Создание динамического массива
IntArray createIntArray(int initialCapacity = 10) {
  IntArray arr;
  arr.data = new int[initialCapacity];
  arr.size = 0;
  arr.capacity = initialCapacity;
  return arr;
}

// Добавление элемента в динамический массив
void pushBack(IntArray& arr, int value) {
  if (arr.size >= arr.capacity) {
    int newCapacity = arr.capacity * 2;
    int* newData = new int[newCapacity];
    for (int i = 0; i < arr.size; i++) {
      newData[i] = arr.data[i];
    }
    delete[] arr.data;
    arr.data = newData;
    arr.capacity = newCapacity;
  }
  arr.data[arr.size++] = value;
}

// Очистка динамического массива
void clearIntArray(IntArray& arr) {
  delete[] arr.data;
  arr.data = nullptr;
  arr.size = 0;
  arr.capacity = 0;
}

// Присвоение номеров вершинам ДБД дерева в порядке обхода уровней
void assignLevelNumbers(DBDNode* root) {
  if (root == nullptr) return;

  Queue q = createQueue();
  enqueue(q, root);
  int counter = 1;

  while (!isQueueEmpty(q)) {
    DBDNode* current = dequeueDBDNode(q);
    current->number = counter++;

    if (current->left != nullptr) {
      enqueue(q, current->left);
    }
    if (current->right != nullptr) {
      enqueue(q, current->right);
    }
  }

  clearQueue(q);
}

// Присвоение номеров вершинам AVL дерева в порядке обхода уровней
void assignLevelNumbers(AVLNode* root) {
  if (root == nullptr) return;

  Queue q = createQueue();
  enqueue(q, root);
  int counter = 1;

  while (!isQueueEmpty(q)) {
    AVLNode* current = dequeueAVLNode(q);
    current->number = counter++;

    if (current->left != nullptr) {
      enqueue(q, current->left);
    }
    if (current->right != nullptr) {
      enqueue(q, current->right);
    }
  }

  clearQueue(q);
}

// Вычисление высоты ДБД дерева
int getTreeHeight(DBDNode* root) {
  if (root == nullptr) {
    return 0;
  }

  int leftHeight = getTreeHeight(root->left);
  int rightHeight = getTreeHeight(root->right);

  return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Вычисление высоты AVL дерева
int getTreeHeight(AVLNode* root) {
  if (root == nullptr) {
    return 0;
  }

  int leftHeight = getTreeHeight(root->left);
  int rightHeight = getTreeHeight(root->right);

  return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Обход слева-направо по номерам (левое-корень-правое) для ДБД дерева
void leftToRightTraversal(DBDNode* root, IntArray& result) {
  if (root == nullptr) {
    return;
  }

  leftToRightTraversal(root->left, result);
  pushBack(result, root->number);
  leftToRightTraversal(root->right, result);
}

// Обход слева-направо по номерам (левое-корень-правое) для AVL дерева
void leftToRightTraversal(AVLNode* root, IntArray& result) {
  if (root == nullptr) {
    return;
  }

  leftToRightTraversal(root->left, result);
  pushBack(result, root->number);
  leftToRightTraversal(root->right, result);
}

// Вывод узлов ДБД дерева на определенном уровне
void printLevel(DBDNode* root, int level) {
  if (root == nullptr) {
    return;
  }

  if (level == 1) {
    cout << root->key << "(" << root->number << ") ";
  } else if (level > 1) {
    printLevel(root->left, level - 1);
    printLevel(root->right, level - 1);
  }
}

// Вывод узлов AVL дерева на определенном уровне
void printLevel(AVLNode* root, int level) {
  if (root == nullptr) {
    return;
  }

  if (level == 1) {
    cout << root->key << "(" << root->number << ") ";
  } else if (level > 1) {
    printLevel(root->left, level - 1);
    printLevel(root->right, level - 1);
  }
}

// Вывод ДБД дерева по уровням
void printTreeByLevels(DBDNode* root) {
  int height = getTreeHeight(root);
  cout << endl << "DBD Tree by level:" << endl;

  for (int level = 1; level <= height; level++) {
    cout << "Level " << level << ": ";
    printLevel(root, level);
    cout << endl;
  }
}

// Вывод AVL дерева по уровням
void printTreeByLevels(AVLNode* root) {
  int height = getTreeHeight(root);
  cout << endl << "AVL Tree by level:" << endl;

  for (int level = 1; level <= height; level++) {
    cout << "Level " << level << ": ";
    printLevel(root, level);
    cout << endl;
  }
}

// Очистка памяти ДБД дерева
void freeTree(DBDNode* root) {
  if (root == nullptr) {
    return;
  }

  freeTree(root->left);
  freeTree(root->right);
  delete root;
}

// Очистка памяти AVL дерева
void freeTree(AVLNode* root) {
  if (root == nullptr) {
    return;
  }

  freeTree(root->left);
  freeTree(root->right);
  delete root;
}

// Генерация случайного числа в диапазоне
int randomInt(int min, int max) { return min + (rand() % (max - min + 1)); }

// Генерация массива уникальных случайных чисел
void generateUniqueRandomArray(int arr[], int size, int minVal = 1,
                               int maxVal = 1000) {
  for (int i = 0; i < size; i++) {
    bool unique;
    int value;

    do {
      unique = true;
      value = randomInt(minVal, maxVal);

      for (int j = 0; j < i; j++) {
        if (arr[j] == value) {
          unique = false;
          break;
        }
      }
    } while (!unique);

    arr[i] = value;
  }
}

// Вывод массива
void printArray(int arr[], int size, const string& title = "Массив") {
  cout << title << ": ";
  for (int i = 0; i < size; i++) {
    cout << arr[i] << " ";
  }
  cout << endl;
}

// Подсчет количества узлов в ДБД дереве
int countNodes(DBDNode* root) {
  if (root == nullptr) {
    return 0;
  }
  return 1 + countNodes(root->left) + countNodes(root->right);
}

// Подсчет количества узлов в AVL дереве
int countNodes(AVLNode* root) {
  if (root == nullptr) {
    return 0;
  }
  return 1 + countNodes(root->left) + countNodes(root->right);
}

// Вычисление контрольной суммы для ДБД дерева
int calculateChecksum(DBDNode* root) {
  if (root == nullptr) {
    return 0;
  }
  return root->key + calculateChecksum(root->left) +
         calculateChecksum(root->right);
}

// Вычисление контрольной суммы для AVL дерева
int calculateChecksum(AVLNode* root) {
  if (root == nullptr) {
    return 0;
  }
  return root->key + calculateChecksum(root->left) +
         calculateChecksum(root->right);
}

// Вычисление суммы длин путей до всех вершин ДБД дерева
void calculateTotalPathLength(DBDNode* root, int currentDepth,
                              int& totalPathLength) {
  if (root == nullptr) {
    return;
  }

  totalPathLength += currentDepth;

  calculateTotalPathLength(root->left, currentDepth + 1, totalPathLength);
  calculateTotalPathLength(root->right, currentDepth + 1, totalPathLength);
}

// Вычисление суммы длин путей до всех вершин AVL дерева
void calculateTotalPathLength(AVLNode* root, int currentDepth,
                              int& totalPathLength) {
  if (root == nullptr) {
    return;
  }

  totalPathLength += currentDepth;

  calculateTotalPathLength(root->left, currentDepth + 1, totalPathLength);
  calculateTotalPathLength(root->right, currentDepth + 1, totalPathLength);
}

// Вычисление средней высоты ДБД дерева
double calculateAverageHeight(DBDNode* root) {
  if (root == nullptr) {
    return 0.0;
  }

  int totalPathLength = 0;
  calculateTotalPathLength(root, 1, totalPathLength);

  int totalNodes = countNodes(root);
  return static_cast<double>(totalPathLength) / totalNodes;
}

// Вычисление средней высоты AVL дерева
double calculateAverageHeight(AVLNode* root) {
  if (root == nullptr) {
    return 0.0;
  }

  int totalPathLength = 0;
  calculateTotalPathLength(root, 1, totalPathLength);

  int totalNodes = countNodes(root);
  return static_cast<double>(totalPathLength) / totalNodes;
}

void printBorder() {
  for (int i = 0; i < 65; i++) {
    cout << "-";
  }
  cout << endl;
}

// Финальная таблица для сравнения ДБД и AVL
void printFinalTable(DBDNode* dbdTree, AVLNode* avlTree) {
  printBorder();
  cout << "| n=100    | Size      | Control. sum   | Height  | Avg. Height |"
       << endl;
  printBorder();

  // АВЛ
  int sizeAVL = countNodes(avlTree);
  int checksumAVL = calculateChecksum(avlTree);
  int heightAVL = getTreeHeight(avlTree);
  double avgHeightAVL = calculateAverageHeight(avlTree);

  cout << "| AVL      | " << setw(9) << sizeAVL << " | " << setw(14)
       << checksumAVL << " | " << setw(7) << heightAVL << " | " << setw(11)
       << fixed << setprecision(2) << avgHeightAVL << " |" << endl;

  // ДБД
  int sizeDBD = countNodes(dbdTree);
  int checksumDBD = calculateChecksum(dbdTree);
  int heightDBD = getTreeHeight(dbdTree);
  double avgHeightDBD = calculateAverageHeight(dbdTree);

  cout << "| DBD      | " << setw(9) << sizeDBD << " | " << setw(14)
       << checksumDBD << " | " << setw(7) << heightDBD << " | " << setw(11)
       << fixed << setprecision(2) << avgHeightDBD << " |" << endl;

  printBorder();
  cout << endl;
}

int main() {
  srand(time(0));

  const int SIZE = 100;
  int randomArray[SIZE];

  // Генерация случайного массива из 100 вершин
  generateUniqueRandomArray(randomArray, SIZE, 1, 100);

  cout << "Случайный массив из 100 веришн:" << endl;
  printArray(randomArray, SIZE, "");
  cout << endl;

  // Построение ДБД (задание 3)
  cout << "=== ДБД ===" << endl;
  DBDNode* rootDBD = nullptr;
  for (int i = 0; i < SIZE; i++) {
    rootDBD = insertDBDWrapper(rootDBD, randomArray[i]);
  }

  assignLevelNumbers(rootDBD);
  printTreeByLevels(rootDBD);

  IntArray traversalResultDBD = createIntArray();
  leftToRightTraversal(rootDBD, traversalResultDBD);

  cout << endl << "Обход слева-направо: ";
  for (int i = 0; i < traversalResultDBD.size; i++) {
    cout << traversalResultDBD.data[i] << " ";
  }
  cout << endl << endl;
  clearIntArray(traversalResultDBD);

  // Построение AVL дерева
  cout << "=== АВЛ ===" << endl;
  AVLNode* rootAVL = nullptr;
  for (int i = 0; i < SIZE; i++) {
    rootAVL = insertAVL(rootAVL, randomArray[i]);
  }

  assignLevelNumbers(rootAVL);
  printTreeByLevels(rootAVL);

  IntArray traversalResultAVL = createIntArray();
  leftToRightTraversal(rootAVL, traversalResultAVL);

  cout << endl << "Обход слева-направо: ";
  for (int i = 0; i < traversalResultAVL.size; i++) {
    cout << traversalResultAVL.data[i] << " ";
  }
  cout << endl << endl;
  clearIntArray(traversalResultAVL);

  // Сравнительная таблица
  cout << "=== Сравнительная таблица ДБД и АВЛ ===" << endl;
  printFinalTable(rootDBD, rootAVL);

  // Очистка памяти
  freeTree(rootDBD);
  freeTree(rootAVL);

  return 0;
}
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <random>
#include <memory>
#include <chrono>
#include <limits>
#include <sstream>

using namespace std;

// Структуры данных 
struct Node 
{
    int data;
    shared_ptr<Node> next;

    Node(int value = 0) : data(value), next(nullptr) {}
};

struct Queue 
{
    shared_ptr<Node> front;
    shared_ptr<Node> rear;
    size_t size;

    Queue() : front(nullptr), rear(nullptr), size(0) {}

    void push(int value)
    {
        auto newNode = make_shared<Node>(value);
        if (!rear) 
        {
            front = rear = newNode;
        }
        else 
        {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    void pop() {
        if (front) {
            front = front->next;
            if (!front) {
                rear = nullptr;
            }
            size--;
        }
    }

    int front_value() {
        return front ? front->data : -1;
    }

    bool empty() {
        return front == nullptr;
    }
};

// Функция для преобразования числа в строку
string intToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

// Функция для ввода целого числа с проверкой
int inputInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число от " << minVal << " до " << maxVal << ": ";
        }
        else {
            break;
        }
    }
    return value;
}

// Функция для генерации случайной матрицы смежности
vector<vector<int>> generateAdjacencyMatrix(int n) {
    srand(time(0));  
    vector<vector<int>> matrix(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int hasEdge = rand() % 2;  
            if (hasEdge == 1) {
                matrix[i][j] = 1;
                matrix[j][i] = 1;
            }
        }
    }
    return matrix;
}

// Функция для вывода матрицы смежности
void printMatrix(const vector<vector<int>>& matrix) {
    int n = matrix.size();
    cout << "Матрица смежности графа (" << n << "x" << n << "):" << endl;
    cout << "   ";
    for (int i = 0; i < n; i++) {
        cout << i << " ";
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        for (int j = 0; j < n; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

// Поиск расстояний с использованием стандартного queue
vector<int> BFSD_queue(const vector<vector<int>>& G, int v) {
    int n = G.size();
    vector<int> DIST(n, -1);
    queue<int> Q;

    DIST[v] = 0;
    Q.push(v);

    while (!Q.empty()) {
        int current = Q.front();
        Q.pop();

        for (int i = 0; i < n; i++) {
            if (G[current][i] == 1 && DIST[i] == -1) {
                DIST[i] = DIST[current] + 1;
                Q.push(i);
            }
        }
    }

    return DIST;
}

// Поиск расстояний с использованием моей структуры Queue
vector<int> BFSD_customQueue(const vector<vector<int>>& G, int v) {
    int n = G.size();
    vector<int> DIST(n, -1);
    Queue Q;

    DIST[v] = 0;
    Q.push(v);

    while (!Q.empty()) {
        int current = Q.front_value();
        Q.pop();

        for (int i = 0; i < n; i++) {
            if (G[current][i] == 1 && DIST[i] == -1) {
                DIST[i] = DIST[current] + 1;
                Q.push(i);
            }
        }
    }

    return DIST;
}

// Преобразование матрицы смежности в список смежности
vector<vector<int>> matrixToList(const vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<vector<int>> adjList(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                adjList[i].push_back(j);
            }
        }
    }
    return adjList;
}

// Поиск расстояний для списка смежности с использованием стандартного queue
vector<int> BFSD_adjList_queue(const vector<vector<int>>& adjList, int v) {
    int n = adjList.size();
    vector<int> DIST(n, -1);
    queue<int> Q;

    DIST[v] = 0;
    Q.push(v);

    while (!Q.empty()) {
        int current = Q.front();
        Q.pop();

        for (int neighbor : adjList[current]) {
            if (DIST[neighbor] == -1) {
                DIST[neighbor] = DIST[current] + 1;
                Q.push(neighbor);
            }
        }
    }

    return DIST;
}

// Поиск расстояний в глубину с использованием стека (матрица смежности)
vector<int> DFSD_matrix(const vector<vector<int>>& G, int v) {
    int n = G.size();
    vector<int> DIST(n, -1);
    stack<int> S;

    DIST[v] = 0;
    S.push(v);

    while (!S.empty()) {
        int current = S.top();
        S.pop();

        for (int i = 0; i < n; i++) {
            if (G[current][i] == 1 && DIST[i] == -1) {
                DIST[i] = DIST[current] + 1;
                S.push(i);
            }
        }
    }

    return DIST;
}

// Поиск расстояний в глубину для списка смежности
vector<int> DFSD_adjList(const vector<vector<int>>& adjList, int v) {
    int n = adjList.size();
    vector<int> DIST(n, -1);
    stack<int> S;

    DIST[v] = 0;
    S.push(v);

    while (!S.empty()) {
        int current = S.top();
        S.pop();

        for (int neighbor : adjList[current]) {
            if (DIST[neighbor] == -1) {
                DIST[neighbor] = DIST[current] + 1;
                S.push(neighbor);
            }
        }
    }

    return DIST;
}

// Функция для вывода вектора расстояний
void printDistances(const vector<int>& DIST, int startVertex) {
    cout << "Расстояния от вершины " << startVertex << ":" << endl;
    for (int i = 0; i < DIST.size(); i++) {
        if (DIST[i] == -1) {
            cout << "Вершина " << i << ": недостижима" << endl;
        }
        else {
            cout << "Вершина " << i << ": " << DIST[i] << endl;
        }
    }
    cout << endl;
}

// Функция для измерения времени выполнения
template<typename Func>
long long measureTime(Func func) {
    auto start = chrono::high_resolution_clock::now();
    func();
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

// Функция: построил матрицу расстояний BFS 
vector<vector<int>> buildBFSDistanceMatrix(const vector<vector<int>>& G) {
    int n = G.size();
    vector<vector<int>> distMatrix(n, vector<int>(n, -1));

    for (int v = 0; v < n; v++) {
        auto distances = BFSD_queue(G, v);  
        for (int u = 0; u < n; u++) {
            distMatrix[v][u] = distances[u];
        }
    }
    return distMatrix;
}

// Функция: построил матрицу расстояний DFS 
vector<vector<int>> buildDFSDistanceMatrix(const vector<vector<int>>& G) {
    int n = G.size();
    vector<vector<int>> distMatrix(n, vector<int>(n, -1));

    for (int v = 0; v < n; v++) {
        auto distances = DFSD_matrix(G, v);
        for (int u = 0; u < n; u++) {
            distMatrix[v][u] = distances[u];
        }
    }
    return distMatrix;
}

// Функция: вывести матрицу расстояний
void printDistanceMatrix(const vector<vector<int>>& distMatrix, const string& title) {
    int n = distMatrix.size();
    cout << title << ":" << endl;
    cout << "   ";
    for (int j = 0; j < n; j++) {
        cout << j << " ";
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << i << ":  ";
        for (int j = 0; j < n; j++) {
            if (distMatrix[i][j] == -1) {
                cout << "" << " ";
            }
            else {
                cout << distMatrix[i][j] << " ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

int main() {
    system("chcp 1251");
    cout << "=== ЛАБОРАТОРНАЯ РАБОТА №9 ПОИСК РАССТОЯНИЙ В ГРАФЕ ===" << endl;
 
    // Ввод параметров графа
    int n = inputInt("Введите количество вершин графа (3-50): ", 3, 50);
    int startVertex = inputInt("Введите начальную вершину обхода (0-" + intToString(n - 1) + "): ", 0, n - 1);

    cout << endl << "Параметры графа:" << endl;
    cout << "- Количество вершин: " << n << endl;
    cout << "- Начальная вершина: " << startVertex << endl << endl;

    // Задание 1
    cout << "ЗАДАНИЕ 1" << endl;
    cout << "==========" << endl;

    // 1. Генерация матрицы смежности
    auto matrix = generateAdjacencyMatrix(n);
    printMatrix(matrix);

    // 2. Поиск расстояний с использованием queue
    cout << "1. Поиск расстояний в ширину (стандартный queue):" << endl;
    auto distances1 = BFSD_queue(matrix, startVertex);
    printDistances(distances1, startVertex);

    cout << "2. Поиск расстояний в ширину (мой вариант):" << endl;
    auto distances2 = BFSD_customQueue(matrix, startVertex);
    printDistances(distances2, startVertex);

    // 3. Реализация для списков смежности
    cout << "ЗАДАНИЕ 1 (списки смежности)" << endl;
    cout << "==============================" << endl;

    auto adjList = matrixToList(matrix);
    cout << "Список смежности:" << endl;
    for (int i = 0; i < adjList.size(); i++) {
        cout << "Вершина " << i << ": ";
        for (int neighbor : adjList[i]) {
            cout << neighbor << " ";
        }
        cout << endl;
    }
    cout << endl;

    cout << "3. Поиск расстояний в ширину (список смежности):" << endl;
    auto distances3 = BFSD_adjList_queue(adjList, startVertex);
    printDistances(distances3, startVertex);

    // Задание 2*
    cout << "ЗАДАНИЕ 2* (поиск в глубину)" << endl;
    cout << "=============================" << endl;

    // 1. Поиск расстояний на основе обхода в глубину (матрица)
    cout << "4. Поиск в глубину (матрица смежности):" << endl;
    auto distances4 = DFSD_matrix(matrix, startVertex);
    printDistances(distances4, startVertex);

    // 2. Поиск расстояний на основе обхода в глубину (список смежности)
    cout << "5. Поиск в глубину (список смежности):" << endl;
    auto distances5 = DFSD_adjList(adjList, startVertex);
    printDistances(distances5, startVertex);

    // Проверка корректности всех алгоритмов
    cout << "ПРОВЕРКА КОРРЕКТНОСТИ" << endl;
    cout << "=====================" << endl;

    // Проверяем только BFS алгоритмы между собой
    bool bfsCorrect = true;
    for (int i = 0; i < n; i++) {
        if (distances1[i] != distances2[i] || distances1[i] != distances3[i]) {
            bfsCorrect = false;
            break;
        }
    }

    // Проверяем DFS алгоритмы между собой
    bool dfsCorrect = true;
    for (int i = 0; i < n; i++) {
        if (distances4[i] != distances5[i]) {
            dfsCorrect = false;
            break;
        }
    }

    if (bfsCorrect) {
        cout << "+ BFS алгоритмы дали одинаковые результаты!" << endl;
    }
    else {
        cout << "- Обнаружены расхождения в BFS алгоритмах!" << endl;
    }

    if (dfsCorrect) {
        cout << "+ DFS алгоритмы дали одинаковые результаты!" << endl;
    }
    else {
        cout << "- Обнаружены расхождения в DFS алгоритмах!" << endl;
    }

    // Сравниваем BFS и DFS (ожидаем расхождения)
    bool bfsVsDfsCorrect = true;
    for (int i = 0; i < n; i++) {
        if (distances1[i] != distances4[i]) {
            bfsVsDfsCorrect = false;
            break;
        }
    }

    if (!bfsVsDfsCorrect) {
        cout << "! BFS и DFS дали разные результаты (DFS не гарантирует кратчайшие пути)" << endl;
    }
    else {
        cout << "+ BFS и DFS дали одинаковые результаты (в данном графе DFS нашел оптимальные пути)" << endl;
    }
    cout << endl;

    // Дополнительный анализ графа - РАЗДЕЛЬНЫЙ ДЛЯ BFS И DFS
    cout << "АНАЛИЗ ГРАФА" << endl;
    cout << "============" << endl;

    // Анализ для BFS алгоритмов
    int bfsReachable = 0;
    int bfsMaxDistance = 0;
    for (int i = 0; i < n; i++) {
        if (distances1[i] != -1) {
            bfsReachable++;
            if (distances1[i] > bfsMaxDistance) {
                bfsMaxDistance = distances1[i];
            }
        }
    }

    // Анализ для DFS алгоритмов
    int dfsReachable = 0;
    int dfsMaxDistance = 0;
    for (int i = 0; i < n; i++) {
        if (distances4[i] != -1) {
            dfsReachable++;
            if (distances4[i] > dfsMaxDistance) {
                dfsMaxDistance = distances4[i];
            }
        }
    }

    cout << "BFS алгоритмы (кратчайшие пути):" << endl;
    cout << "  Достижимые вершины: " << bfsReachable << " из " << n << endl;
    cout << "  Максимальное расстояние: " << bfsMaxDistance << endl;
    cout << "  Недостижимые вершины: " << n - bfsReachable << endl;

    cout << "DFS алгоритмы (возможны неоптимальные пути):" << endl;
    cout << "  Достижимые вершины: " << dfsReachable << " из " << n << endl;
    cout << "  Максимальное расстояние: " << dfsMaxDistance << endl;
    cout << "  Недостижимые вершины: " << n - dfsReachable << endl;

    // Показываем примеры расхождений
    cout << endl << "ПРИМЕРЫ РАСХОЖДЕНИЙ BFS vs DFS:" << endl;
    int discrepancyCount = 0;
    for (int i = 0; i < n && discrepancyCount < 5; i++) {
        if (distances1[i] != distances4[i]) {
            cout << "  Вершина " << i << ": BFS=" << distances1[i] << ", DFS=" << distances4[i] << endl;
            discrepancyCount++;
        }
    }
    if (discrepancyCount == 0) {
        cout << "  Расхождений не обнаружено" << endl;
    }
    cout << endl;

    // 4. Построение и вывод матриц расстояний BFS и DFS
    cout << "МАТРИЦЫ РАССТОЯНИЙ" << endl;
    cout << "================" << endl;

    auto bfsDistMatrix = buildBFSDistanceMatrix(matrix);
    printDistanceMatrix(bfsDistMatrix, "Матрица расстояний BFS (кратчайшие пути)");

    auto dfsDistMatrix = buildDFSDistanceMatrix(matrix);
    printDistanceMatrix(dfsDistMatrix, "Матрица расстояний DFS (не обязательно краткие)");

    // Сравнение матриц: сколько ячеек не совпадает?
    int mismatchCount = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (bfsDistMatrix[i][j] != dfsDistMatrix[i][j]) {
                mismatchCount++;
            }
        }
    }
    cout << "Количество несовпадающих расстояний (BFS vs DFS): " << mismatchCount << " из " << n * n << endl;



    // 3. Оценка времени работы алгоритмов для больших графов
    char choice;
    cout << "Хотите выполнить сравнение времени для больших графов? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y' || choice == 'н' || choice == 'Н') {
        cout << endl << "СРАВНЕНИЕ ВРЕМЕНИ РАБОТЫ АЛГОРИТМОВ" << endl;
        cout << "===================================" << endl;

        vector<int> sizes = { 100, 200, 500 };

        for (int size : sizes) {
            cout << "Граф порядка " << size << ":" << endl;

            auto testMatrix = generateAdjacencyMatrix(size);
            auto testAdjList = matrixToList(testMatrix);

            long long timeBFS_matrix = measureTime([&]() {
                BFSD_queue(testMatrix, 0);
                });

            long long timeBFS_list = measureTime([&]() {
                BFSD_adjList_queue(testAdjList, 0);
                });

            long long timeDFS_matrix = measureTime([&]() {
                DFSD_matrix(testMatrix, 0);
                });

            long long timeDFS_list = measureTime([&]() {
                DFSD_adjList(testAdjList, 0);
                });

            cout << "  BFS (матрица): " << timeBFS_matrix << " мкс" << endl;
            cout << "  BFS (список):  " << timeBFS_list << " мкс" << endl;
            cout << "  DFS (матрица): " << timeDFS_matrix << " мкс" << endl;
            cout << "  DFS (список):  " << timeDFS_list << " мкс" << endl;
            cout << endl;
        }
    }

    cout << "Лабораторная работа завершена!" << endl;

    return 0;
}
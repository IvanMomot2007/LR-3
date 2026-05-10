#include <iostream>
#include <Windows.h>

using namespace std;

class GraphElement
{
protected:
    int id;
public:
    GraphElement() : id(0) {}
    GraphElement(int id) : id(id) {}
    GraphElement(const GraphElement& other) : id(other.id) {}

    virtual ~GraphElement() {}

    virtual void printInfo() const = 0;

    int getId() const { return id; }

    virtual bool isArc() const { return false; }
    virtual int getFromVertexId() const { return -1; }
    virtual int getToVertexId() const { return -1; }
};

class Vertex : public GraphElement
{
public:
    Vertex() : GraphElement() {}
    Vertex(int id) : GraphElement(id) {}
    Vertex(const Vertex& other) : GraphElement(other) {}

    void printInfo() const override
    {
        cout << "Vertex ID: " << id << endl;
    }
};
class GraphArc : public GraphElement
{
private:
    int fromVertexId;
    int toVertexId;

public:
    GraphArc() : GraphElement(), fromVertexId(0), toVertexId(0) {}
    GraphArc(int id, int from, int to) : GraphElement(id), fromVertexId(from), toVertexId(to) {}
    GraphArc(const GraphArc& other) : GraphElement(other),
        fromVertexId(other.fromVertexId), toVertexId(other.toVertexId) {
    }

    void printInfo() const override
    {
        cout << "Arc ID: " << id << ", From Vertex ID: " << fromVertexId
            << ", To Vertex ID: " << toVertexId << endl;
    }

    bool isArc() const override { return true; }
    int getFromVertexId() const override { return fromVertexId; }
    int getToVertexId() const override { return toVertexId; }
};

class GraphContainer
{
private:
    GraphElement** elements;
    int capacity;
    int count;

    void expand() {
        capacity *= 2;
        GraphElement** newElements = new GraphElement * [capacity];
        for (int i = 0; i < count; i++) {
            newElements[i] = elements[i];
        }
        delete[] elements;
        elements = newElements;
    }

    void dfsHelper(int currentVertex, bool* visited, int matrixSize) const {
        visited[currentVertex] = true;
        cout << currentVertex << " ";

        for (int i = 0; i < count; i++) {
            if (elements[i]->isArc() && elements[i]->getFromVertexId() == currentVertex) {
                int nextVertex = elements[i]->getToVertexId();
                if (!visited[nextVertex]) {
                    dfsHelper(nextVertex, visited, matrixSize);
                }
            }
        }
    }

public:
    GraphContainer() : capacity(10), count(0) {
        elements = new GraphElement * [capacity];
    }

    ~GraphContainer() {
        for (int i = 0; i < count; i++) {
            delete elements[i];
        }
        delete[] elements;
    }

    void addElement(GraphElement* element) {
        if (count == capacity) {
            expand();
        }
        elements[count++] = element;
    }

    void printAll() const {
        cout << "Список усіх елементів графа:" << endl;
        for (int i = 0; i < count; i++) {
            elements[i]->printInfo();
        }
    }

    void printAdjacencyMatrix() const {
        cout << "\nМатриця суміжності:" << endl;
        int maxVertexId = -1;
        for (int i = 0; i < count; i++) {
            if (!elements[i]->isArc() && elements[i]->getId() > maxVertexId) {
                maxVertexId = elements[i]->getId();
            }
        }
        if (maxVertexId == -1) return;

        int size = maxVertexId + 1;
        int** matrix = new int* [size];
        for (int i = 0; i < size; i++) matrix[i] = new int[size]();

        for (int i = 0; i < count; i++) {
            if (elements[i]->isArc()) {
                matrix[elements[i]->getFromVertexId()][elements[i]->getToVertexId()] = 1;
            }
        }

        cout << "В\\В\t";
        for (int i = 0; i < size; i++) cout << i << "\t";
        cout << "\n";
        for (int i = 0; i < size; i++) {
            cout << i << " |\t";
            for (int j = 0; j < size; j++) cout << matrix[i][j] << "\t";
            cout << "\n";
        }
        for (int i = 0; i < size; i++) delete[] matrix[i];
        delete[] matrix;
    }

    void printIncidenceMatrix() const {
        cout << "\nМатриця інцидентності:" << endl;
        int maxVertexId = -1, arcCount = 0;
        for (int i = 0; i < count; i++) {
            if (!elements[i]->isArc() && elements[i]->getId() > maxVertexId) maxVertexId = elements[i]->getId();
            if (elements[i]->isArc()) arcCount++;
        }
        if (maxVertexId == -1 || arcCount == 0) return;

        int vSize = maxVertexId + 1;
        int** matrix = new int* [vSize];
        for (int i = 0; i < vSize; i++) matrix[i] = new int[arcCount]();

        int arcIdx = 0;
        for (int i = 0; i < count; i++) {
            if (elements[i]->isArc()) {
                matrix[elements[i]->getFromVertexId()][arcIdx] = 1;
                matrix[elements[i]->getToVertexId()][arcIdx] = -1;
                arcIdx++;
            }
        }

        cout << "В\\Д\t";
        for (int j = 0; j < arcCount; j++) cout << "e" << j << "\t";
        cout << "\n";
        for (int i = 0; i < vSize; i++) {
            cout << i << " |\t";
            for (int j = 0; j < arcCount; j++) cout << matrix[i][j] << "\t";
            cout << "\n";
        }
        for (int i = 0; i < vSize; i++) delete[] matrix[i];
        delete[] matrix;
    }

    void executeAlgorithm_DFS(int startVertex) const {
        cout << "\nАлгоритм DFS від вершини " << startVertex << ":" << endl;
        int maxVertexId = -1;
        for (int i = 0; i < count; i++) {
            if (!elements[i]->isArc() && elements[i]->getId() > maxVertexId) maxVertexId = elements[i]->getId();
        }
        if (startVertex > maxVertexId) return;

        bool* visited = new bool[maxVertexId + 1]();
        cout << "Порядок обходу: ";
        dfsHelper(startVertex, visited, maxVertexId + 1);
        cout << endl;
        delete[] visited;
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    GraphContainer graph;

    graph.addElement(new Vertex(0));
    graph.addElement(new Vertex(1));
    graph.addElement(new Vertex(2));
    graph.addElement(new Vertex(3));

    graph.addElement(new GraphArc(101, 0, 1));
    graph.addElement(new GraphArc(102, 0, 2));
    graph.addElement(new GraphArc(103, 1, 3));
    graph.addElement(new GraphArc(104, 2, 3));
    graph.addElement(new GraphArc(105, 3, 0));

    graph.printAll();
    graph.printAdjacencyMatrix();
    graph.printIncidenceMatrix();
    graph.executeAlgorithm_DFS(0);
}
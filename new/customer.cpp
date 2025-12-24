#include <iostream>
#include <fstream>
#include <string>
#include "customer.h"
using namespace std;

// 全局变量：链表头指针
Node* head = NULL;

// 初始化链表
void initList() {
    head = new Node;
    head->next = NULL;
}

// 添加客户信息
void addCustomer() {
    Node* newNode = new Node;
    Node* p = head;
    
    cout << "请输入客户ID：";
    cin >> newNode->data.id;
    
    // 检查ID是否已存在
    while (p->next != NULL) {
        p = p->next;
        if (p->data.id == newNode->data.id) {
            cout << "该客户ID已存在，添加失败！" << endl;
            delete newNode;
            return;
        }
    }
    
    cout << "请输入客户姓名：";
    cin >> newNode->data.name;
    cout << "请输入联系电话：";
    cin >> newNode->data.phone;
    cout << "请输入总消费金额：";
    cin >> newNode->data.totalSpend;
    
    // 根据消费金额计算积分和会员等级
    newNode->data.points = (int)(newNode->data.totalSpend * 10); // 1元=10积分
    if (newNode->data.totalSpend >= 10000) {
        newNode->data.level = "钻石会员";
    } else if (newNode->data.totalSpend >= 5000) {
        newNode->data.level = "黄金会员";
    } else if (newNode->data.totalSpend >= 2000) {
        newNode->data.level = "白银会员";
    } else {
        newNode->data.level = "普通会员";
    }
    
    newNode->next = NULL;
    p->next = newNode;
    
    cout << "客户信息添加成功！" << endl;
    saveToFile();
}

// 删除客户信息
void deleteCustomer() {
    string id;
    cout << "请输入要删除的客户ID：";
    cin >> id;
    
    Node* p = head;
    Node* q = NULL;
    bool found = false;
    
    while (p->next != NULL) {
        q = p->next;
        if (q->data.id == id) {
            found = true;
            p->next = q->next;
            delete q;
            cout << "客户信息删除成功！" << endl;
            saveToFile();
            break;
        }
        p = p->next;
    }
    
    if (!found) {
        cout << "未找到该客户信息！" << endl;
    }
}

// 修改客户信息
void modifyCustomer() {
    string id;
    cout << "请输入要修改的客户ID：";
    cin >> id;
    
    Node* p = head->next;
    bool found = false;
    
    while (p != NULL) {
        if (p->data.id == id) {
            found = true;
            cout << "当前客户信息：" << endl;
            cout << "ID：" << p->data.id << "，姓名：" << p->data.name << "，电话：" << p->data.phone << "，总消费：" << p->data.totalSpend << "，积分：" << p->data.points << "，等级：" << p->data.level << endl;
            
            cout << "请输入新的客户姓名：";
            cin >> p->data.name;
            cout << "请输入新的联系电话：";
            cin >> p->data.phone;
            cout << "请输入新的总消费金额：";
            cin >> p->data.totalSpend;
            
            // 重新计算积分和会员等级
            p->data.points = (int)(p->data.totalSpend * 10);
            if (p->data.totalSpend >= 10000) {
                p->data.level = "钻石会员";
            } else if (p->data.totalSpend >= 5000) {
                p->data.level = "黄金会员";
            } else if (p->data.totalSpend >= 2000) {
                p->data.level = "白银会员";
            } else {
                p->data.level = "普通会员";
            }
            
            cout << "客户信息修改成功！" << endl;
            saveToFile();
            break;
        }
        p = p->next;
    }
    
    if (!found) {
        cout << "未找到该客户信息！" << endl;
    }
}

// 显示所有客户信息
void displayCustomers() {
    Node* p = head->next;
    if (p == NULL) {
        cout << "暂无客户信息！" << endl;
        return;
    }
    
    cout << "\n================== 客户信息列表 ==================" << endl;
    cout << "ID\t姓名\t电话\t\t总消费\t积分\t会员等级" << endl;
    cout << "------------------------------------------------" << endl;
    
    while (p != NULL) {
        cout << p->data.id << "\t" << p->data.name << "\t" << p->data.phone << "\t" << p->data.totalSpend << "\t" << p->data.points << "\t" << p->data.level << endl;
        p = p->next;
    }
    
    cout << "================================================" << endl;
}

// 基于顺序表的顺序查找
Customer* sequentialSearch(string id) {
    int size = 0;
    Customer* arr = listToArray(size);
    
    for (int i = 0; i < size; i++) {
        if (arr[i].id == id) {
            return &arr[i];
        }
    }
    
    return NULL;
}

// 基于链表的顺序查找
Customer* linkedListSearch(string id) {
    Node* p = head->next;
    
    while (p != NULL) {
        if (p->data.id == id) {
            return &(p->data);
        }
        p = p->next;
    }
    
    return NULL;
}

// 基于二叉排序树的查找（简化实现）
Customer* binarySearch(string id) {
    // 先将链表转换为数组并排序
    int size = 0;
    Customer* arr = listToArray(size);
    if (size == 0) return NULL;
    
    // 对数组进行排序（根据ID）
    for (int i = 1; i < size; i++) {
        Customer temp = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].id > temp.id) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
    
    // 二分查找
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid].id == id) {
            return &arr[mid];
        } else if (arr[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    return NULL;
}

// 直接插入排序
void insertSort() {
    int size = 0;
    Customer* arr = listToArray(size);
    if (size <= 1) return;
    
    for (int i = 1; i < size; i++) {
        Customer temp = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].totalSpend > temp.totalSpend) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
    
    arrayToList(arr, size);
    cout << "直接插入排序完成！" << endl;
    saveToFile();
}

// 简单选择排序
void selectionSort() {
    int size = 0;
    Customer* arr = listToArray(size);
    if (size <= 1) return;
    
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j].totalSpend < arr[minIndex].totalSpend) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(&arr[i], &arr[minIndex]);
        }
    }
    
    arrayToList(arr, size);
    cout << "简单选择排序完成！" << endl;
    saveToFile();
}

// 冒泡排序
void bubbleSort() {
    int size = 0;
    Customer* arr = listToArray(size);
    if (size <= 1) return;
    
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].totalSpend > arr[j + 1].totalSpend) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    
    arrayToList(arr, size);
    cout << "冒泡排序完成！" << endl;
    saveToFile();
}

// 快速排序
void quickSort() {
    int size = 0;
    Customer* arr = listToArray(size);
    if (size <= 1) return;
    
    quickSortRecursive(arr, 0, size - 1);
    arrayToList(arr, size);
    cout << "快速排序完成！" << endl;
    saveToFile();
}

// 辅助函数：交换两个客户信息
void swap(Customer* a, Customer* b) {
    Customer temp = *a;
    *a = *b;
    *b = temp;
}

// 辅助函数：将链表转换为数组
Customer* listToArray(int& size) {
    // 先计算链表长度
    Node* p = head->next;
    size = 0;
    while (p != NULL) {
        size++;
        p = p->next;
    }
    
    if (size == 0) return NULL;
    
    // 创建数组并复制数据
    Customer* arr = new Customer[size];
    p = head->next;
    for (int i = 0; i < size; i++) {
        arr[i] = p->data;
        p = p->next;
    }
    
    return arr;
}

// 辅助函数：将数组转换为链表
void arrayToList(Customer* arr, int size) {
    // 清空原链表
    Node* p = head->next;
    Node* q;
    while (p != NULL) {
        q = p;
        p = p->next;
        delete q;
    }
    head->next = NULL;
    
    // 重新构建链表
    p = head;
    for (int i = 0; i < size; i++) {
        Node* newNode = new Node;
        newNode->data = arr[i];
        newNode->next = NULL;
        p->next = newNode;
        p = p->next;
    }
    
    delete[] arr;
}

// 辅助函数：快速排序的划分函数
int partition(Customer* arr, int low, int high) {
    Customer pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j].totalSpend <= pivot.totalSpend) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// 辅助函数：递归实现快速排序
void quickSortRecursive(Customer* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortRecursive(arr, low, pi - 1);
        quickSortRecursive(arr, pi + 1, high);
    }
}

// 保存客户信息到文件
void saveToFile() {
    ofstream outFile("customers.txt", ios::out);
    if (!outFile) {
        cout << "文件打开失败！" << endl;
        return;
    }
    
    Node* p = head->next;
    while (p != NULL) {
        outFile << p->data.id << " " << p->data.name << " " << p->data.phone << " " << p->data.totalSpend << " " << p->data.points << " " << p->data.level << endl;
        p = p->next;
    }
    
    outFile.close();
}

// 从文件加载客户信息
void loadFromFile() {
    ifstream inFile("customers.txt", ios::in);
    if (!inFile) {
        cout << "文件打开失败，将创建新文件！" << endl;
        return;
    }
    
    // 清空原链表
    Node* p = head->next;
    Node* q;
    while (p != NULL) {
        q = p;
        p = p->next;
        delete q;
    }
    head->next = NULL;
    
    // 从文件读取数据
    while (!inFile.eof()) {
        Node* newNode = new Node;
        inFile >> newNode->data.id >> newNode->data.name >> newNode->data.phone >> newNode->data.totalSpend >> newNode->data.points >> newNode->data.level;
        
        if (newNode->data.id.empty()) {
            delete newNode;
            break;
        }
        
        newNode->next = NULL;
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    
    inFile.close();
    cout << "客户信息加载成功！" << endl;
}
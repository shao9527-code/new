#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

// 客户信息结构体
typedef struct {
    string id;          // 客户ID
    string name;        // 客户姓名
    string phone;       // 联系电话
    double totalSpend;  // 总消费金额
    int points;         // 积分
    string level;       // 会员等级
} Customer;

// 链表节点结构体
typedef struct Node {
    Customer data;
    struct Node* next;
} Node;

// 全局变量：链表头指针
extern Node* head;

// 函数声明
// 初始化链表
void initList();

// 添加客户信息
void addCustomer();

// 删除客户信息
void deleteCustomer();

// 修改客户信息
void modifyCustomer();

// 显示所有客户信息
void displayCustomers();

// 查找客户信息
// 1. 基于顺序表的顺序查找
Customer* sequentialSearch(string id);

// 2. 基于链表的顺序查找
Customer* linkedListSearch(string id);

// 3. 基于二叉排序树的查找（这里简化为链表实现，实际可扩展）
Customer* binarySearch(string id);

// 排序客户信息
// 1. 直接插入排序
void insertSort();

// 2. 简单选择排序
void selectionSort();

// 3. 冒泡排序
void bubbleSort();

// 4. 快速排序
void quickSort();

// 辅助函数：交换两个客户信息
void swap(Customer* a, Customer* b);

// 辅助函数：将链表转换为数组
Customer* listToArray(int& size);

// 辅助函数：将数组转换为链表
void arrayToList(Customer* arr, int size);

// 辅助函数：快速排序的划分函数
int partition(Customer* arr, int low, int high);

// 辅助函数：递归实现快速排序
void quickSortRecursive(Customer* arr, int low, int high);

// 保存客户信息到文件
void saveToFile();

// 从文件加载客户信息
void loadFromFile();

#endif // CUSTOMER_H
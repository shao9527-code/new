#include <iostream>
#include "customer.h"
using namespace std;

// 显示菜单
void showMenu() {
    cout << "\n=============================================" << endl;
    cout << "           客户消费积分管理系统            " << endl;
    cout << "=============================================" << endl;
    cout << "1. 添加客户信息" << endl;
    cout << "2. 删除客户信息" << endl;
    cout << "3. 修改客户信息" << endl;
    cout << "4. 显示所有客户信息" << endl;
    cout << "5. 查找客户信息" << endl;
    cout << "6. 排序客户信息" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=============================================" << endl;
    cout << "请输入您的选择（0-6）：";
}

// 显示查找子菜单
void showSearchMenu() {
    cout << "\n--------------- 查找方式 ---------------" << endl;
    cout << "1. 基于顺序表的顺序查找" << endl;
    cout << "2. 基于链表的顺序查找" << endl;
    cout << "3. 基于二叉排序树的查找" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "----------------------------------------" << endl;
    cout << "请输入查找方式（0-3）：";
}

// 显示排序子菜单
void showSortMenu() {
    cout << "\n--------------- 排序方式 ---------------" << endl;
    cout << "1. 直接插入排序" << endl;
    cout << "2. 简单选择排序" << endl;
    cout << "3. 冒泡排序" << endl;
    cout << "4. 快速排序" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "----------------------------------------" << endl;
    cout << "请输入排序方式（0-4）：";
}

int main() {
    int choice;
    
    // 初始化链表
    initList();
    
    // 从文件加载客户信息
    loadFromFile();
    
    while (true) {
        showMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:  // 添加客户信息
                addCustomer();
                break;
            case 2:  // 删除客户信息
                deleteCustomer();
                break;
            case 3:  // 修改客户信息
                modifyCustomer();
                break;
            case 4:  // 显示所有客户信息
                displayCustomers();
                break;
            case 5:  // 查找客户信息
                {
                    int searchChoice;
                    string id;
                    Customer* result;
                    
                    while (true) {
                        showSearchMenu();
                        cin >> searchChoice;
                        
                        if (searchChoice == 0) break;
                        
                        cout << "请输入要查找的客户ID：";
                        cin >> id;
                        
                        switch (searchChoice) {
                            case 1:  // 基于顺序表的顺序查找
                                result = sequentialSearch(id);
                                break;
                            case 2:  // 基于链表的顺序查找
                                result = linkedListSearch(id);
                                break;
                            case 3:  // 基于二叉排序树的查找
                                result = binarySearch(id);
                                break;
                            default:
                                cout << "无效的查找方式！" << endl;
                                continue;
                        }
                        
                        if (result != NULL) {
                            cout << "\n找到客户信息：" << endl;
                            cout << "ID：" << result->id << endl;
                            cout << "姓名：" << result->name << endl;
                            cout << "电话：" << result->phone << endl;
                            cout << "总消费：" << result->totalSpend << endl;
                            cout << "积分：" << result->points << endl;
                            cout << "会员等级：" << result->level << endl;
                        } else {
                            cout << "未找到该客户信息！" << endl;
                        }
                    }
                }
                break;
            case 6:  // 排序客户信息
                {
                    int sortChoice;
                    
                    while (true) {
                        showSortMenu();
                        cin >> sortChoice;
                        
                        if (sortChoice == 0) break;
                        
                        switch (sortChoice) {
                            case 1:  // 直接插入排序
                                insertSort();
                                displayCustomers();
                                break;
                            case 2:  // 简单选择排序
                                selectionSort();
                                displayCustomers();
                                break;
                            case 3:  // 冒泡排序
                                bubbleSort();
                                displayCustomers();
                                break;
                            case 4:  // 快速排序
                                quickSort();
                                displayCustomers();
                                break;
                            default:
                                cout << "无效的排序方式！" << endl;
                                break;
                        }
                    }
                }
                break;
            case 0:  // 退出系统
                cout << "感谢使用客户消费积分管理系统，再见！" << endl;
                return 0;
            default:
                cout << "无效的选择，请重新输入！" << endl;
                break;
        }
    }
    
    return 0;
}
//// Farm_Money_GTA5.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
////
//
//#include <windows.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <conio.h>
//
//#pragma comment(lib, "User32.lib")
//
//
//#include "errors.h"
//
//void main(void)
//{
//    RECT lpRect;
//    POINT pt;
//    HWND hwnd;
//    TCHAR buff[100];
//    int X, Y;
//    Sleep(50000);
//    GetCursorPos(&pt);
//    //получаем дескриптор окна
//    hwnd = WindowFromPoint(pt);
//    if (!hwnd)
//    {
//        printf("Error FindWindow: %d\n", GetLastError());
//        _getch();
//        exit(1);
//    }
//    //получаем имя класса
//    if (!GetClassName(hwnd, buff, 100))
//    {
//        printf("Error GetClassName: %d\n", GetLastError());
//        _getch();
//        exit(2);
//    }
//    //получаем расположение окна
//    if (!GetWindowRect(hwnd, &lpRect))
//    {
//        printf("Error GetWindowRect: %d\n", GetLastError());
//        _getch();
//        exit(3);
//    }
//    printf("left(uX) = %d, top(uY) = %d\nright(lX) = %d, bottom(lY) = %d\n", lpRect.left, lpRect.top, lpRect.right, lpRect.bottom);
//    //получаем позицию курсора(знаю что 2 раз зря)
//    if (!GetCursorPos(&pt))
//    {
//        printf("Error GetCursorPos: %d\n", GetLastError());
//        _getch();
//        exit(4);
//    }
//    //вычисляем размер окна
//    X = lpRect.bottom - lpRect.top;
//    Y = lpRect.right - lpRect.left;
//    printf("Width = %d, height = %d\n", Y, X);
//    //вычисляем положение курсора
//    pt.x = pt.x - lpRect.left;
//    pt.y = pt.y - lpRect.top;
//    printf("x = %d, y = %d\n", pt.x, pt.y);
//    //нажимаем левую кнопку мыши по координатам
//    SendMessage(hwnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELONG(pt.x, pt.y));
//    //отпускаем левую кнопку мыши по координатам
//    SendMessage(hwnd, WM_LBUTTONUP, 0, MAKELONG(pt.x, pt.y));
//    printf("success\n");
//    _getch();
//}
//
//// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
//// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"
//
//// Советы по началу работы 
////   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
////   2. В окне Team Explorer можно подключиться к системе управления версиями.
////   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
////   4. В окне "Список ошибок" можно просматривать ошибки.
////   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
////   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.

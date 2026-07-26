// Farm_Money_GTA5.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <string>
#include <cstringt.h>
#include <cstring>


#include <baseapi.h>
#include <allheaders.h>
#include <iostream> 
#include "errors.h"
#include <Windows.h>
#include "gdiplus.h"

using namespace std;
#pragma comment(lib, "User32.lib")
#pragma comment(lib, "Gdiplus.lib")

int GetEncoderClsid(const WCHAR* format, CLSID* pClsid)
{
    UINT  num = 0;          // number of image encoders
    UINT  size = 0;         // size of the image encoder array in bytes

    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0)
        return -1;  // Failure

    Gdiplus::ImageCodecInfo* pImageCodecInfo = (Gdiplus::ImageCodecInfo*)(malloc(size));
    if (pImageCodecInfo == NULL)
        return -1;  // Failure

    GetImageEncoders(num, size, pImageCodecInfo);

    for (UINT j = 0; j < num; ++j)
    {
        if (wcscmp(pImageCodecInfo[j].MimeType, format) == 0)
        {
            *pClsid = pImageCodecInfo[j].Clsid;
            free(pImageCodecInfo);
            return j;  // Success
        }
    }

    free(pImageCodecInfo);
    return -1;  // Failure
}

void screenshot(POINT a, POINT b)
{
    int w = b.x - a.x;
    int h = b.y - a.y;

    if (w <= 0) return;
    if (h <= 0) return;

    HDC     hScreen = GetDC(HWND_DESKTOP);
    HDC     hDc = CreateCompatibleDC(hScreen);
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreen, w, h);
    HGDIOBJ old_obj = SelectObject(hDc, hBitmap);
    BitBlt(hDc, 0, 0, w, h, hScreen, a.x, a.y, SRCCOPY);

    Gdiplus::Bitmap bitmap(hBitmap, NULL);
    CLSID clsid;

    GetEncoderClsid(L"image/png", &clsid);

    //GDI+ expects Unicode filenames
    bitmap.Save(L"test.png", &clsid);

    SelectObject(hDc, old_obj);
    DeleteDC(hDc);
    ReleaseDC(HWND_DESKTOP, hScreen);
    DeleteObject(hBitmap);
}



int main()
{
    char с;
    //POINT cPt;

    Sleep(60000);
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
    RECT      rc;
    GetClientRect(GetDesktopWindow(), &rc);
    POINT a{ 0, 0 };
    POINT b{ 1366, 768 };

    const char* argv = "test.png";
    tesseract::TessBaseAPI tessApi;
    tessApi.Init(NULL, "eng");// тут data каталог в котором лежат файлы *.traineddata,
    tessApi.SetVariable("tessedit_char_whitelist", "0123456789/");
    //tessApi.SetPageSegMode(tesseract::PSM_AUTO_OSD);
    // а rus указывает какой именно из них использовать

begin:
    try {
        
        while (1) {
            if (_kbhit())
            {
                if (_getch() == 0x1B) break;
            }
            SetCursorPos(1000, 650);
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);//сделать ставку(это типа главное меню)
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            Sleep(100);

            Sleep(1000);
            
            screenshot(a, b);

            Sleep(1000);


            //keybd_event(VK_SNAPSHOT, 0, 0, 0);
            //keybd_event(VK_SNAPSHOT, 0, KEYEVENTF_KEYUP, 0);
            

            PIX* pix = pixRead(argv);// считываем картинку из файла с именем,
            // переданным первым аргументом, это функционал Leptonica
            tessApi.SetImage(pix);// говорим tesseract, что распознавать нужно эту картинку
            char* text[6];
            int nums[6], num, min = 2147483647;
            for (int j = 0; j < 6; j++) {
                tessApi.SetRectangle(132, 246 + j * 86, 40, 30);
                text[j] = tessApi.GetUTF8Text();//распознаём
                string str = text[j];
                size_t t = str.find('/');
                str = str.erase(t);
                nums[j] = std::atoi(str.c_str());
                if (min > nums[j]) {
                    min = nums[j];
                    num = j;
                }
            }


            //---генерируем имя файла в который будет записан распознанный текст
            char* fileName = NULL;
            long prefixLength;
            const char* lastDotPosition = strrchr(argv, '.');
            prefixLength = lastDotPosition - argv;
            fileName = new char[prefixLength + 5];
            strncpy(fileName, argv, prefixLength);
            strcpy(fileName + prefixLength, ".txt\0");
            //---
            FILE* outF = fopen(fileName, "w");
            for (int j = 0; j < 6; j++) {
                fprintf(outF, "%s", text[j]);
            }
            fclose(outF);
            //---
            pixDestroy(&pix);


            //scanf("%d", &с);




            //Sleep(20000);

            Sleep(1000);
            SetCursorPos(132, 246 + num * 86);
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);//выбираем лошадь
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            Sleep(100);

            Sleep(1000);
            Sleep(100);
            SetCursorPos(1087, 371);
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);//Удерживаем для увеличения ставки
            Sleep(10000);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            Sleep(100);

            Sleep(1000);
            Sleep(100);
            SetCursorPos(900, 550);
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);//Сделать ставку
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            Sleep(100);

            Sleep(43000); // ждем пока бегают

            SetCursorPos(700, 700);
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);//Поставить снова
            Sleep(100);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            Sleep(100);

            Sleep(1000);
        }
    }
    catch (exception ex) {
        std::cout << "Error-Trying Again\n";
        std::cerr << ex.what();
        Sleep(100);
        keybd_event(VK_ESCAPE, 0x01, 0, 0);
        keybd_event(VK_ESCAPE, 0x01, KEYEVENTF_KEYUP, 0);
        Sleep(1000);
        goto begin;
    }
    return 0;
    Gdiplus::GdiplusShutdown(gdiplusToken);
    //printf("Succes! %d %d",cPt.x, cPt.y);
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.

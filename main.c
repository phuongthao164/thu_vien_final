#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include "doc_gia.h"
#include "sach.h"
#include "phieu_muon_tra.h"
#include "thong_ke.h"

// Hàm hiển thị menu
void display_menu(){
    printf("\n===== CHỌN CHỨC NĂNG ĐỂ BẮT ĐẦU =====\n");
    printf("1. Quản lý độc giả\n");
    printf("2. Quản lý sách\n");
    printf("3. Lập phiếu mượn trả\n");
    printf("4. Thống kê\n");
    printf("0. Thoát\n");
}

// Hàm chính
int main(){
    setlocale(LC_ALL, ".UTF8");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int chon;
    // Hàm bổ sung chức năng chọn option
    extern int read_int_safe(const char *prompt, int *out); 

    printf("\n===== CHÀO MỪNG BẠN ĐẾN VỚI HỆ THỐNG THƯ VIỆN ABC =====\n");
    do {
        display_menu();
        if (!read_int_safe("Chọn chức năng: ", &chon)) {
            printf("  -> Nhập không hợp lệ!\n");
            continue;
        }        

        switch(chon) {
            case 1:            
                quan_ly_doc_gia();  // Hàm quản lý độc giả
                break;
            case 2:
                quan_ly_sach();    // Hàm quản lý sách
                break;
            case 3:
                quan_ly_phieu();     // Hàm quản lý phiếu mượn trả sách
                break;
            case 4:
                thong_ke_co_ban();  // Thống kê
                break;
            case 0:
                printf("Thoát chương trình.\n");
                break;
            default:
                printf("Chọn không hợp lệ. Thử lại nhé!\n");
        }
    } while (chon != 0);
    return 0;
}


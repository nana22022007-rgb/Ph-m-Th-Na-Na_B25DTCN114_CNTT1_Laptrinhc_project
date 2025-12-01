#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_EMP 100

//1. DINH NGHIA CAU TRUC DU LIEU
typedef struct {
    char empId[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDay;
} Employee;

Employee empList[MAX_EMP];
int empCount = 0;   
// ===== CHAM CONG (TIMESHEET) =====
typedef struct {
    char logId[20];     
    char empId[20];    
    char date[20];      
    char status[10];    
} TimeSheet;

TimeSheet tsList[500];
int tsCount = 0;
int autoLogId = 1;


// 2. CAC HAM TIEN ICH 

// ham xoa ky tu enter
void removeNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int isValidDate(int d, int m, int y) {
    if (y < 1900 && y>2100)
        return 0;

    if (m < 1 || m > 12)
        return 0;

    int daysInMonth;

    switch (m) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            daysInMonth = 31;
            break;

        case 4: case 6: case 9: case 11:
            daysInMonth = 30;
            break;

        case 2:
            if ((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0))
                daysInMonth = 29;  
            else
                daysInMonth = 28;
            break;
    }

    if (d < 1 || d > daysInMonth)
        return 0;

    return 1;
}

// ham kiem tra rong
int isEmpty(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) return 0;
    }
    return 1;
}
// ham kiem tra id co bi trung khong
int isIdDuplicate(char *id) {
    for (int i = 0; i < empCount; i++) {
        if (strcmp(empList[i].empId, id) == 0) return 1;
    }
    return 0;
}

double readDouble(const char *prompt) {
    char buffer[50];
    double value;
    while (1) {
        printf("%s", prompt);
        fgets(buffer, sizeof(buffer), stdin);
        removeNewline(buffer);
        if (isEmpty(buffer)) {
            printf("=> Loi: Khong duoc de trong!\n");
            continue;
        }
        if (sscanf(buffer, "%lf", &value) != 1 || value <= 0) {
            printf("=> Loi: Phai nhap so duong!\n");
            continue;
        }
        return value;
    }
}

// Ham nhap so nguyen co kiem tra
int readInt(const char *prompt) {
    char buffer[50];
    int value;
    while (1) {
        printf("%s", prompt);
        fgets(buffer, sizeof(buffer), stdin);
        removeNewline(buffer);
        if (isEmpty(buffer)) {
            printf("=> Loi: Khong duoc de trong!\n");
            continue;
        }
        if (sscanf(buffer, "%d", &value) != 1 || value < 0) { // Ngay cong co the = 0
            printf("=> Loi: Phai nhap so nguyen khong am!\n");
            continue;
        }
        return value;
    }
}

//3. CAC CHUC NANG CHINH (F01 - F05)

// F01: Them nhan vien
void addEmployee() {
    if (empCount >= MAX_EMP) {
        printf("=> Loi: Danh sach da day!\n");
        return;
    }

    Employee e;
    int valid;

    printf("\n--- NHAP THONG TIN NHAN VIEN MOI ---\n");

    do {
        printf("Nhap Ma NV: ");
        fgets(e.empId, sizeof(e.empId), stdin);
        removeNewline(e.empId);
        if (isEmpty(e.empId)) {
            printf("=> Loi: Ma NV khong duoc de trong!\n");
            valid = 0;
        } else if (isIdDuplicate(e.empId)) {
            printf("=> Loi: Ma NV da ton tai!\n");
            valid = 0;
        } else valid = 1;
    } while (!valid);


    do {
        printf("Nhap Ten NV: ");
        fgets(e.name, sizeof(e.name), stdin);
        removeNewline(e.name);
        if (isEmpty(e.name)) {
            printf("=> Loi: Ten NV khong duoc de trong!\n");
            valid = 0;
        } else valid = 1;
    } while (!valid);


    do {
        printf("Nhap Chuc vu: ");
        fgets(e.position, sizeof(e.position), stdin);
        removeNewline(e.position);
		if (isEmpty(e.position)) {
            printf("=> Loi: Chuc vu khong duoc de trong!\n");
            valid = 0;
        } else valid = 1;
    } while (!valid);


    e.baseSalary = readDouble("Nhap Luong co ban: ");
    e.workDay = readInt("Nhap Ngay cong hien tai: ");

    empList[empCount++] = e; 
    printf("=> Them nhan vien thanh cong!\n");
}

// F02: Cap nhat ho so
void updateEmployee() {
    char searchEmpId[20];
    int pos = -1;

    printf("\n--- CAP NHAT HO SO NHAN VIEN ---\n");

    while (1) {
        printf("Nhap Ma NV can cap nhat: ");
        fgets(searchEmpId, sizeof(searchEmpId), stdin);
        removeNewline(searchEmpId);
        if (isEmpty(searchEmpId)) {
            printf("=> Khong duoc de trong!\n");
            continue;
        }
        break;
    }

    for (int i = 0; i < empCount; i++) {
        if (strcmp(empList[i].empId, searchEmpId) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("=> Thong bao: Khong tim thay nhan vien co ma %s\n", searchEmpId);
        return;
    }


    printf("Tim thay nhan vien: %s (Chuc vu cu: %s, Luong cu: %.0f)\n", 
            empList[pos].name, empList[pos].position, empList[pos].baseSalary);

    do {
        printf("Nhap Chuc vu moi: ");
        fgets(empList[pos].position, sizeof(empList[pos].position), stdin);
        removeNewline(empList[pos].position);
        if (isEmpty(empList[pos].position)) {
            printf("=> Loi: Chuc vu khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    empList[pos].baseSalary = readDouble("Nhap Luong co ban moi: ");

    printf("=> Cap nhat thanh cong!\n");
}

// F03: Xoa nhan vien 
void deleteEmployee() {
    char deleteEmpId[20];
    int pos = -1;

    printf("\n--- SA THAI / XOA NHAN VIEN ---\n");
    
    // Nhap ID
    while (1) {
        printf("Nhap Ma NV can xoa: ");
        fgets(deleteEmpId, sizeof(deleteEmpId), stdin);
        removeNewline(deleteEmpId);
        if (isEmpty(deleteEmpId)) {
            printf("=> Loi: Khong duoc de trong!\n");
            continue;
        }
        break;
    }

    // Tim kiem
    for (int i = 0; i < empCount; i++) {
        if (strcmp(empList[i].empId, deleteEmpId) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("=> Loi: Khong tim thay nhan vien co ma %s\n", deleteEmpId);
        return;
    }

    // Hoi xac nhan
    printf("Tim thay: %s - Chuc vu: %s\n", empList[pos].name, empList[pos].position);
    printf("CANH BAO: Ban co chac chan muon xoa? (y/n): ");
    char confirm;
    scanf(" %c", &confirm); // Them khoang trang truoc %c de xoa bo dem
    while(getchar() != '\n'); // Don rac thua 

    if (confirm == 'y' || confirm == 'Y') {
        // Thuc hien xoa (don mang)
        for (int i = pos; i < empCount - 1; i++) {
            empList[i] = empList[i + 1];
        }
        empCount--;
        printf("=> Xoa thanh cong!\n");
} else {
        printf("=> Da huy thao tac xoa.\n");
    }
}

// F04: Hien thi danh sach co phan trang
void displayEmployeeList() {
    if (empCount == 0) {
        printf("=> Danh sach nhan vien dang trong!\n");
        return;
    }

    int perPage = 3;      // So nhan vien moi trang
    int total = empCount;
    int totalPages = (total + perPage - 1) / perPage;
    int currentPage = 1;

    while (1) {
        system("cls");  

        printf("\n====================== DANH SACH NHAN VIEN (Trang %d/%d) ======================\n", currentPage, totalPages);
        printf("%-10s | %-20s | %-15s | %-12s | %-5s\n", "Ma NV", "Ten NV", "Chuc vu", "Luong", "Cong");
        printf("---------------------------------------------------------------------------\n");

        int start = (currentPage - 1) * perPage;
        int end   = start + perPage;
        if (end > total) end = total;

        for (int i = start; i < end; i++) {
            printf("%-10s | %-20s | %-15s | %-12.0lf | %-5d\n",
                empList[i].empId,
                empList[i].name,
                empList[i].position,
                empList[i].baseSalary,
                empList[i].workDay);
        }

        printf("---------------------------------------------------------------------------\n");
        printf("Trang %d/%d  |  n: Trang sau  |  p: Trang truoc  |  q: Thoat\n", currentPage, totalPages);
        printf("Nhap lua chon: ");

        char c;
        scanf(" %c", &c);
        while (getchar() != '\n'); 

        if (c == 'n' || c == 'N') {
            if (currentPage < totalPages) currentPage++;
        }
        else if (c == 'p' || c == 'P') {
            if (currentPage > 1) currentPage--;
        }
        else if (c == 'q' || c == 'Q') {
            break;
        }
    }
}


// F05: Tra cuu nhan vien theo Ten
void searchEmployee() {
    char searchName[50];
    int found = 0;

    if (empCount == 0) {
        printf("=> Danh sach rong, khong co gi de tim!\n");
        return;
    }

    printf("\n--- TRA CUU NHAN VIEN ---\n");
    while (1) {
        printf("Nhap ten nhan vien can tim: ");
        fgets(searchName, sizeof(searchName), stdin);
        removeNewline(searchName);
        if (isEmpty(searchName)) {
            printf("=> Loi: Ten khong duoc de trong!\n");
            continue;
        }
        break;
    }

    printf("\nKet qua tim kiem cho \"%s\":\n", searchName);
    printf("%-10s | %-20s | %-15s\n", "Ma NV", "Ten NV", "Chuc vu");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < empCount; i++) {
        // strstr tim chuoi con, khong phan biet vi tri
        if (strstr(empList[i].name, searchName) != NULL) {
            printf("%-10s | %-20s | %-15s\n", 
                   empList[i].empId, empList[i].name, empList[i].position);
            found = 1;
        }
    }

    if (!found) {
        printf("=> Khong tim thay nhan vien nao!\n");
    }
}
// F06: Sap xep danh sach theo luong co ban (Tang / Giam)
void sortEmployeeList() {
    if (empCount == 0) {
        printf("=> Danh sach nhan vien dang trong!\n");
        return;
    }

    char choice;

    // Nhap lua chon
    while (1) {
        printf("\n--- SAP XEP DANH SACH NHAN VIEN ---\n");
        printf("Chon kieu sap xep:\n");
        printf("T - Tang dan\n");
        printf("G - Giam dan\n");
        printf("Nhap lua chon: ");

        scanf(" %c", &choice);
        while (getchar() != '\n');

        if (choice == 'T' || choice == 't' || choice == 'G' || choice == 'g')
            break;

        printf("=> Loi: Lua chon chi duoc T hoac G!\n");
    }

    //  Bubble Sort
    for (int i = 0; i < empCount - 1; i++) {
        for (int j = 0; j < empCount - i - 1; j++) {

            int cmp = 0;

            if (choice == 'T' || choice == 't') {
                // Tang dan
                cmp = empList[j].baseSalary > empList[j + 1].baseSalary;
            } else {
                // Giam dan
                cmp = empList[j].baseSalary < empList[j + 1].baseSalary;
            }

            if (cmp) {
                Employee tmp = empList[j];
                empList[j] = empList[j + 1];
                empList[j + 1] = tmp;
            }
        }
    }

    printf("=> Sap xep thanh cong! Danh sach sau sap xep:\n");
    displayEmployeeList();  
}
//F07
void timeSheetCheckIn() {
    char empId[20];
    char checkInDate[20];
    int pos = -1;

    printf("\n--- CHAM CONG CHO NHAN VIEN ---\n");

    // 1. Nhap Ma NV va kiem tra ton tai
    while (1) {
        printf("Nhap Ma NV can cham cong: ");
        fgets(empId, sizeof(empId), stdin);
        removeNewline(empId);

        if (isEmpty(empId)) {
            printf("=> Loi: Ma NV khong duoc de trong!\n");
            continue;
        }

        for (int i = 0; i < empCount; i++) {
            if (strcmp(empList[i].empId, empId) == 0) {
                pos = i;
                break;
            }
        }

        if (pos == -1) {
            printf("=> Thong bao: Khong tim thay nhan vien co ma [%s]!\n", empId);
            return;
        }
        break;
    }

    // 2. Nhap ngay cham cong + kiem tra hop le
    while (1) {
        printf("Nhap ngay cham cong (vd: 1/1/2025): ");
        fgets(checkInDate, sizeof(checkInDate), stdin);
        removeNewline(checkInDate);

        if (isEmpty(checkInDate)) {
            printf("=> Loi: Ngay cham cong khong duoc de trong!\n");
            continue;
        }

        int d, m, y;

        // Tach d/m/y, cho phep 1 so
        if (sscanf(checkInDate, "%d/%d/%d", &d, &m, &y) != 3) {
            printf("=> Loi: Dinh dang ngay khong hop le! Dinh dang dung: dd/mm/yyyy\n");
            continue;
        }

        // FIX LOI: nam phai co dung 4 chu so
        if (y < 1000 || y > 9999) {
            printf("=> Loi: Nam khong hop le! (Nam phai co 4 chu so)\n");
            continue;
        }

        // Kiem tra hop le theo lich
        if (!isValidDate(d, m, y)) {
            printf("=> Loi: Ngay khong hop le!\n");
            continue;
        }

        // Chuan hoa ve dang dd/mm/yyyy
        sprintf(checkInDate, "%02d/%02d/%04d", d, m, y);

        break;
    }

    // 3. Kiem tra trung lap cham cong
    for (int i = 0; i < tsCount; i++) {
        if (strcmp(tsList[i].empId, empId) == 0 &&
            strcmp(tsList[i].date, checkInDate) == 0) {
            printf("=> Thong bao: Nhan vien [%s] da duoc cham cong vao ngay nay roi!\n", empId);
            return;
        }
    }

    // 4. Tao record moi
    TimeSheet newTs;
    sprintf(newTs.logId, "LOG%04d", autoLogId++);

    strcpy(newTs.empId, empId);
    strcpy(newTs.date, checkInDate);
    strcpy(newTs.status, "Di lam");

    tsList[tsCount++] = newTs;

    // 5. Tang workDay len 1
    empList[pos].workDay += 1;

    printf("=> Thong bao: Cham cong ngay [%s] cho nhan vien [%s] thanh cong.\n",
           checkInDate, empId);
}

// F08: Xem bang cham cong cua mot nhan vien
void viewTimeSheet() {
    char viewEmpId[20];
    int pos = -1;
    int found = 0;

    printf("\n--- XEM BANG CHAM CONG CUA NHAN VIEN ---\n");

    // 1. Nhap Ma NV va kiem tra ton tai
    while (1) {
        printf("Nhap Ma NV can xem bang cham cong: ");
        fgets(viewEmpId, sizeof(viewEmpId), stdin);
        removeNewline(viewEmpId);

        if (isEmpty(viewEmpId)) {
            printf("=> Loi: Ma NV khong duoc de trong!\n");
            continue;
        }

        for (int i = 0; i < empCount; i++) {
            if (strcmp(empList[i].empId, viewEmpId) == 0) {
                pos = i;
                break;
            }
        }

        if (pos == -1) {
            printf("=> Thong bao: Khong tim thay nhan vien co ma [%s]!\n", viewEmpId);
            return;
        }
        break;
    }

    // 2. Hien thi thong tin nhan vien
    printf("\nNhan vien: %s - %s\n", empList[pos].empId, empList[pos].name);
    printf("Chuc vu: %s\n", empList[pos].position);
    printf("Tong ngay cong hien tai: %d ngay\n\n", empList[pos].workDay);

    // 3. In tieu de bang TimeSheet
    printf("%-10s | %-12s | %s\n", "ID Log", "Ngay cham", "Trang thai");
    printf("---------------------------------------\n");

    // 4. Loc va hien thi tat ca record cua nhan vien nay
    for (int i = 0; i < tsCount; i++) {
        if (strcmp(tsList[i].empId, viewEmpId) == 0) {
            printf("%-10s | %-12s | %s\n", tsList[i].logId, tsList[i].date, tsList[i].status);
            found = 1;
        }
    }

    // 5. Neu khong co record nao
    if (!found) {
        printf("Chua co lan cham cong nao.\n");
    }

    printf("\nNhan Enter de tro ve menu chinh...");
    while(getchar() != '\n'); // xoa bo dem
    getchar(); // cho Enter
}
//\4. CHUONG TRINH CHINH
int main() {
    
    strcpy(empList[0].empId, "NV01"); strcpy(empList[0].name, "Nguyen Van A"); 
    strcpy(empList[0].position, "Nhan vien"); empList[0].baseSalary = 5000000; empList[0].workDay = 10;
    strcpy(empList[1].empId, "NV02"); strcpy(empList[1].name, "Tran Thi B"); 
    strcpy(empList[1].position, "Quan ly"); empList[1].baseSalary = 7000000; empList[1].workDay = 12;
    empCount = 2;

    char buffer[100];
    int choice;

    do {
//        system("cls");  
        printf("\n*========= QUAN LY NHAN SU =========*\n");
        printf("|%-35s|\n", "1. Them nhan vien moi");
        printf("|%-35s|\n","2. Cap nhat ho so nhan vien");
        printf("|%-35s|\n","3. Xoa nhan vien (Sa thai)");
        printf("|%-35s|\n","4. Hien thi danh sach");
        printf("|%-35s|\n","5. Tra cuu nhan vien (Tim kiem)");
        printf("|%-35s|\n","6. Sap xep danh sach theo luong");
        printf("|%-35s|\n","7. Cham cong nhan vien");
        printf("|%-35s|\n","8. Xem bang cong nhan vien");
        printf("|%-35s|\n","9. Thoat chuong trinh");
        printf("=====================================\n");
        printf("Nhap lua chon cua ban: ");

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Loi doc du lieu!\n");
            continue;
        }

        
        buffer[strcspn(buffer, "\n")] = 0;

        
        if (sscanf(buffer, "%d", &choice) != 1 || choice < 1 || choice > 9) {
            printf("=> Loi: Vui long nhap so tu 1 den 9!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            continue;
        }

        char *end = buffer;
        strtol(buffer, &end, 10);  
        if (*end != '\0' && !isspace(*end)) {  
            printf("=> Loi: Chi duoc nhap so (1-9), khong duoc nhap chu cai hay ky tu!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            continue;
        }

        switch(choice) {
            case 1: addEmployee(); break;
            case 2: updateEmployee(); break;
            case 3: deleteEmployee(); break;
            case 4: displayEmployeeList(); break;
            case 5: searchEmployee(); break;
            case 6: sortEmployeeList(); break;
            case 7: timeSheetCheckIn(); break;
            case 8: viewTimeSheet(); break;
            case 9: 
                printf("=> Ket thuc chuong trinh. Tam biet!\n"); 
                return 0;
        }
    } while (choice != 9);

    return 0;
}

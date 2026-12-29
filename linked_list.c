#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <stdbool.h>
#include <windows.h>
#define SEARCH_RUNS 10000
//define
typedef struct {
    char ma_ban_ghi[16];
    char ngay_ghi_nhan[16];
    char ma_co_so[16];
    char ten_co_so[64];
    char thanh_pho[32];
    char ma_quan_ly[16];
    char ten_quan_ly[64];
    char ma_khach_hang[16];
    char ten_khach_hang[64];
    char gioi_tinh_kh[16];
    int nam_sinh_kh;
    char so_dien_thoai_kh[16];
    char email_kh[100];
    char goi_tap[64];
    long long gia_goi_vnd;
    char trang_thai_the[32];
    char ma_hlv[16];
    char ten_hlv[64];
    char chuyen_mon_hlv[64];
    char bo_mon[32];
    int thoi_luong_phut;
    long long phi_pt_vnd;
    int danh_gia_kh;
} GymRecord;

typedef struct Node{
    GymRecord data;
    struct Node* next;
}Node;

typedef struct{
    Node* head;
    Node* tail;
    size_t size;
} LinkedList;

void init(LinkedList* A){
    A->head = NULL;
    A->tail = NULL;
    A->size = 0;
}
//them record vao cau truc linkedlist
bool appendRecord(LinkedList* list, GymRecord* record){
    Node* PNode = (Node*)malloc(sizeof(*PNode));

    if(!PNode){
        return false;
    }

    PNode->data = *record;
    PNode->next = NULL;

    if(list->tail){
        list->tail->next = PNode;
    }
    else{
        list->head = PNode;
    }

    list->tail = PNode;
    list->size++;

    return true;
}

void freeList(LinkedList* list){
    while(list->head){
        Node* PNode = list->head;
        list->head = list->head->next;
        free(PNode);
    }
    *list = (LinkedList){0};
}
//luu du lieu vao 1 record
bool parseRecord(char* line, GymRecord* record){
    int read;
    read = sscanf(line,
        " %15[^,],%15[^,],%15[^,],%63[^,],%31[^,],%15[^,],%63[^,],%15[^,],%63[^,],%15[^,],%d,%15[^,],%99[^,],%63[^,],%lld,%31[^,],%15[^,],%63[^,],%63[^,],%31[^,],%d,%lld,%d",
        record->ma_ban_ghi,
        record->ngay_ghi_nhan,
        record->ma_co_so,
        record->ten_co_so,
        record->thanh_pho,
        record->ma_quan_ly,
        record->ten_quan_ly,
        record->ma_khach_hang,
        record->ten_khach_hang,
        record->gioi_tinh_kh,
        &record->nam_sinh_kh,
        record->so_dien_thoai_kh,
        record->email_kh,
        record->goi_tap,
        &record->gia_goi_vnd,
        record->trang_thai_the,
        record->ma_hlv,
        record->ten_hlv,
        record->chuyen_mon_hlv,
        record->bo_mon,
        &record->thoi_luong_phut,
        &record->phi_pt_vnd,
        &record->danh_gia_kh
    );
    return read == 23;
}
//load du lieu csv
bool loadCSV(LinkedList* list, char* filename){
    FILE* file = fopen(filename, "r");

    if(!file){
        perror(filename);
        return false;
    }

    char line[1024];
    GymRecord record = {0};

    if(!fgets(line, sizeof(line), file) || !strchr(line, '\n')){
        fprintf(stderr, "MISSING OR INCOMPLETE CSV HEADER. \n");
        fclose(file);
        return false;
    }

    LinkedList temp;
    init(&temp);
        
    while(fgets(line, sizeof(line), file)){
        if((!strchr(line, '\n') && !feof(file)) ||
           !parseRecord(line, &record) ||
           !appendRecord(&temp, &record)){
            freeList(&temp);
            fclose(file);
            return false;
        }
    }

    bool readError = ferror(file) != 0;
    if(fclose(file) != 0 || readError){
        freeList(&temp);
        return false;
    }

    freeList(list);
    *list = temp;
    return true;
}
//Feature
// SORT - ALGORITHM
//Insertion sort - phi_pt_vnd (ascending)
void InsertionSort_phi_pt_vnd(LinkedList* list){
    Node* sorted = NULL;
    Node* current = list->head;

    while(current){
        Node* next = current->next;
        if(!sorted || current->data.phi_pt_vnd < sorted->data.phi_pt_vnd){
            current->next = sorted;
            sorted = current;
        }
        else{
            Node* temp = sorted;
            while(temp->next && temp->next->data.phi_pt_vnd < current->data.phi_pt_vnd){
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        if(!current->next){
            list->tail = current;
        }
        current = next;
    }
    list->head = sorted;
}
//Insertion Sort - gia_goi_vnd (ascending)
void InsertionSort_gia_goi_vnd(LinkedList* list){
    Node* sorted = NULL;
    Node* current = list->head;

    while(current){
        Node* next = current->next;
        if(!sorted || current->data.gia_goi_vnd < sorted->data.gia_goi_vnd){
            current->next = sorted;
            sorted = current;
        }
        else{
            Node* temp = sorted;
            while(temp->next && temp->next->data.gia_goi_vnd < current->data.gia_goi_vnd){
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        if(!current->next){
            list->tail = current;
        }
        current = next;
    }
    list->head = sorted;
}

// SEARCHING - ALGORITHM
// Sap xep theo truong can tim truoc khi bat dau do thoi gian.
//Binary Search - gia_goi_vnd
Node* BSearch_gia_goi_vnd(LinkedList* list, long long gia_goi){
    Node* left = list->head;
    size_t n = list->size;

    while(n>0){
        size_t half = n/2;
        Node* mid = left;
        for(size_t i = 0; i < half; i++){
            mid = mid->next;
        }
        if(mid->data.gia_goi_vnd == gia_goi){
            return mid;
        }
        else if(mid->data.gia_goi_vnd < gia_goi){
            left = mid->next;
            n = n-half-1;
        }
        else{
            n = half;
        }
    }
    return NULL;
}
//Binary Search - phi_pt_vnd
Node* BSearch_phi_pt_vnd(LinkedList* list, long long phi_pt){
    Node* left = list->head;
    size_t n = list->size;

    while(n>0){
        size_t half = n/2;
        Node* mid = left;
        for(size_t i = 0; i < half; i++){
            mid = mid->next;
        }
        if(mid->data.phi_pt_vnd == phi_pt){
            return mid;
        }
        else if(mid->data.phi_pt_vnd < phi_pt){
            left = mid->next;
            n = n-half-1;
        }
        else{
            n = half;
        }
    }
    return NULL;
}




//Console, data file setup
bool readAmount(long long* amount){
    long long value = 0;
    int ch = getchar();
    bool valid = (ch >= '0' && ch <= '9');

    while(ch != '\n' && ch != EOF){
        int digit = ch - '0';
        if(digit < 0 || digit > 9 || value > (LLONG_MAX - digit) / 10)
            valid = false;
        else if(valid)
            value = value * 10 + digit;
        ch = getchar();
    }

    if(!valid){
        printf("So tien khong hop le. Hay nhap so nguyen khong am.\n");
        return false;
    }
    *amount = value;
    return true;
}

void printSearchResult(Node* found){
    if(!found){
        printf("Khong tim thay ban ghi phu hop.\n");
        return;
    }
    printf("\nMa ban ghi: %s\nKhach hang: %s - %s\n",
           found->data.ma_ban_ghi, found->data.ma_khach_hang,
           found->data.ten_khach_hang);
    printf("Gia goi: %lld VND | Phi PT: %lld VND\n",
           found->data.gia_goi_vnd, found->data.phi_pt_vnd);
}

// Can cot theo so ky tu tieng Viet, vi printf dem so byte UTF-8.
void printCell(char* text, int width){
    int length = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0) - 1;
    printf("%s", text);
    for(int i = length; i < width; i++) putchar(' ');
    printf(" | ");
}

void showFirst10(LinkedList* list){
    if(!list->head){
        printf("Danh sach rong.\n");
        return;
    }

    printf("\n%-8s | %-20s | %-22s | %9s | %9s\n",
           "Ma BG", "Khach hang", "Goi tap", "Gia (VND)", "PT (VND)");
    puts("---------+----------------------+------------------------+-----------+----------");

    Node* p = list->head;
    for(int i = 0; i < 10 && p; i++){
        GymRecord* r = &p->data;
        printf("%-8s | ", r->ma_ban_ghi);
        printCell(r->ten_khach_hang, 20);
        printCell(r->goi_tap, 22);
        printf("%9lld | %9lld\n", r->gia_goi_vnd, r->phi_pt_vnd);
        p = p->next;
    }
}

void showSortedResult(LinkedList* list, bool byPT){
    if(!list->head){
        puts("Danh sach rong.");
        return;
    }

    printf("\nINSERTION SORT | %s tang dan\n", byPT ? "Phi PT" : "Gia goi");
    printf("%6s | %-8s | %-20s | %14s\n", "Vi tri", "Ma BG", "Khach hang",
           byPT ? "Phi PT (VND)" : "Gia goi (VND)");
    puts("-------+----------+----------------------+---------------");

    size_t count = 0, sample = 0;
    long long previous = 0;
    for(Node* p = list->head; p; p = p->next){
        GymRecord* r = &p->data;
        long long value = byPT ? r->phi_pt_vnd : r->gia_goi_vnd;
        if(count > 0 && value < previous){
            printf("[LOI] Sai thu tu tai vi tri %zu va %zu.\n", count, count + 1);
            return;
        }

        // Lay 10 mau cach deu, bao gom ca node dau va node cuoi.
        if(list->size <= 10 || count == sample * (list->size - 1) / 9){
            printf("%6zu | %-8s | ", count + 1, r->ma_ban_ghi);
            printCell(r->ten_khach_hang, 20);
            printf("%14lld\n", value);
            sample++;
        }
        previous = value;
        count++;
    }

    if(count != list->size)
        puts("[LOI] So ban ghi khong khop.");
    else
        printf("[OK] Sap xep thanh cong. Da kiem tra %zu ban ghi.\n", count);
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Khoi tao linked list
    LinkedList list;
    init(&list);

    char filename[256];
    char input[32];
    int choice;
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);

    // Load CSV

    printf("Please enter your data file: ");
    if(!fgets(filename, sizeof(filename), stdin)) return 1;
    filename[strcspn(filename, "\r\n")] = '\0';

    if(!loadCSV(&list, filename)){
        printf("Failed to load data.\n");
        return 1;
    }

    // Menu
    while(1){
        printf("\n+--------------------------------------+\n");
        printf("|           GYM USER MANAGER           |\n");
        printf("+--------------------------------------+\n");
        printf("| So ban ghi: %-25zu|\n", list.size);
        printf("+--------------------------------------+\n");
        printf("| [1] Xem 10 ban ghi dau               |\n");
        printf("|                                      |\n");
        printf("| SAP XEP                              |\n");
        printf("| [2] Insertion Sort - Phi PT tang dan |\n");
        printf("| [3] Insertion Sort - Gia goi tang dan|\n");
        printf("|                                      |\n");
        printf("| TIM KIEM                             |\n");
        printf("| [4] Binary Search - Gia goi          |\n");
        printf("| [5] Binary Search - Phi PT           |\n");
        printf("|                                      |\n");
        printf("| [0] Thoat                            |\n");
        printf("+--------------------------------------+\n");
        printf("Lua chon: ");

        // Kiem tra input
        if(!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\r\n")] = '\0';
        if(strlen(input) != 1 || input[0] < '0' || input[0] > '5'){
            printf("Vui long chon tu 0 den 5.\n");
            continue;
        }

        choice = input[0] - '0';
        if(choice == 0) break;

        switch(choice){
            case 1:
                showFirst10(&list);
                break;
            case 2:
                // Insertion Sort
                QueryPerformanceCounter(&start);
                InsertionSort_phi_pt_vnd(&list);
                QueryPerformanceCounter(&end);
                showSortedResult(&list, true);
                printf("Thoi gian sort: %.6f ms\n",
                       (end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart);
                break;
            case 3:
                QueryPerformanceCounter(&start);
                InsertionSort_gia_goi_vnd(&list);
                QueryPerformanceCounter(&end);
                showSortedResult(&list, false);
                printf("Thoi gian sort: %.6f ms\n",
                       (end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart);
                break;
            case 4: {
                printf("Nhap gia goi (VND): ");
                long long gia_goi;
                if(!readAmount(&gia_goi)) break;

                InsertionSort_gia_goi_vnd(&list);
                // Doc lai key o moi luot khi bien dich voi -O2.
                volatile long long key = gia_goi;
                Node* found = NULL;
                int i;
                QueryPerformanceCounter(&start);
                for(i = 0; i < SEARCH_RUNS; i++){
                    found = BSearch_gia_goi_vnd(&list, key);
                }
                QueryPerformanceCounter(&end);
                double totalUs = (end.QuadPart - start.QuadPart) * 1000000.0 / frequency.QuadPart;
                printSearchResult(found);
                printf("Search trung binh (%d lan): %.6f us/lan\n", i, totalUs / i);
                break;
            }
            case 5: {
                printf("Nhap phi PT (VND): ");
                long long phi_pt;
                if(!readAmount(&phi_pt)) break;

                InsertionSort_phi_pt_vnd(&list);
                // Doc lai key o moi luot khi bien dich voi -O2.
                volatile long long key = phi_pt;
                Node* found = NULL;
                int i;
                QueryPerformanceCounter(&start);
                for(i = 0; i < SEARCH_RUNS; i++){
                    found = BSearch_phi_pt_vnd(&list, key);
                }
                QueryPerformanceCounter(&end);
                double totalUs = (end.QuadPart - start.QuadPart) * 1000000.0 / frequency.QuadPart;
                printSearchResult(found);
                printf("Search trung binh (%d lan): %.6f us/lan\n", i, totalUs / i);
                break;
            }
        }
    }

    // Giai phong bo nho
    freeList(&list);
    return 0;
}

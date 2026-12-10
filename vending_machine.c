#include <stdio.h>

typedef struct {
    char name[20];
    int price;
    int stock;
} Product;

Product product[5] = {
    {"콜라", 1500, 5},
    {"사이다", 1500, 5},
    {"커피", 1200, 5},
    {"생수", 1000, 5},
    {"이온음료", 2000, 5}
};

int money = 0;
int sales = 0;

void showProduct(void) {
    int i;
    printf("\n========== 상품 목록 ==========\n");
    for (i = 0; i < 5; i++) {
        printf("%d. %s / %d원 / 재고 %d개\n",
            i + 1, product[i].name,
            product[i].price, product[i].stock);
    }
    printf("===============================\n");
    printf("현재 잔액 : %d원\n", money);
}

void insertMoney(void) {
    int amount;
    printf("투입할 금액 : ");
    scanf("%d", &amount);
    if (amount <= 0) {
        printf("잘못된 금액입니다.\n");
    } else {
        money += amount;
        printf("현재 잔액 : %d원\n", money);
    }
}

void buyProduct(void) {
    int num;
    showProduct();
    printf("구매할 상품 번호 : ");
    scanf("%d", &num);
    if (num < 1 || num > 5) {
        printf("잘못된 상품 번호입니다.\n");
        return;
    }
    num--;
    if (product[num].stock == 0) {
        printf("품절된 상품입니다.\n");
    } else if (money < product[num].price) {
        printf("잔액이 부족합니다.\n");
    } else {
        money -= product[num].price;
        sales += product[num].price;
        product[num].stock--;
        printf("%s 구매 완료!\n", product[num].name);
        printf("남은 잔액 : %d원\n", money);
    }
}

void returnMoney(void) {
    printf("반환 금액 : %d원\n", money);
    money = 0;
}

void manageStock(void) {
    int num, count;
    showProduct();
    printf("재고를 추가할 상품 번호 : ");
    scanf("%d", &num);
    if (num < 1 || num > 5) {
        printf("잘못된 상품 번호입니다.\n");
        return;
    }
    printf("추가할 수량 : ");
    scanf("%d", &count);
    if (count <= 0) {
        printf("잘못된 수량입니다.\n");
    } else {
        product[num - 1].stock += count;
        printf("재고 추가 완료!\n");
        printf("현재 재고 : %d개\n", product[num - 1].stock);
    }
}

void showSales(void) {
    printf("현재 총매출 : %d원\n", sales);
}

void resetMachine(void) {
    int i;
    returnMoney();
    sales = 0;
    for (i = 0; i < 5; i++) {
        product[i].stock = 5;
    }
    printf("자판기 초기화 완료!\n");
}

int main(void) {
    int menu;
    while (1) {
        printf("\n========== 자판기 프로그램 ==========\n");
        printf("1. 상품 목록 확인\n");
        printf("2. 금액 투입\n");
        printf("3. 상품 구매\n");
        printf("4. 거스름돈 반환\n");
        printf("5. 재고 관리\n");
        printf("6. 매출 확인\n");
        printf("7. 자판기 초기화\n");
        printf("0. 프로그램 종료\n");
        printf("=====================================\n");
        printf("메뉴 선택 : ");
        if (scanf("%d", &menu) != 1) {
            return 0;
        }
        switch (menu) {
            case 1:
                showProduct();
                break;
            case 2:
                insertMoney();
                break;
            case 3:
                buyProduct();
                break;
            case 4:
                returnMoney();
                break;
            case 5:
                manageStock();
                break;
            case 6:
                showSales();
                break;
            case 7:
                resetMachine();
                break;
            case 0:
                returnMoney();
                printf("프로그램을 종료합니다.\n");
                return 0;
            default:
                printf("잘못된 메뉴입니다.\n");
        }
    }
    return 0;
}

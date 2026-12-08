#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#define MAX 100

typedef struct {
    int number;

    char departurePoint[50];
    int departureHour;
    int departureMinute;

    char arrivalPoint[50];
    int arrivalHour;
    int arrivalMinute;

} Train;

int travelTime(Train t);
void printTrain(Train t);

int main() {
    setlocale(LC_CTYPE, ".UTF-8");

    Train trains[MAX];

    int n, i;
    int found = 0;

    printf("Введите количество поездов: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Неверное количество поездов!\n");
        return 1;
    }

    // Ввод информации о поездах
    for (i = 0; i < n; i++) {

        printf("\nПоезд номер %d\n", i + 1);

        printf("Введите номер поезда: ");
        scanf("%d", &trains[i].number);

        printf("Введите пункт отправления: ");
        scanf("%49s", trains[i].departurePoint);

        printf("Введите время отправления (часы минуты): ");
        scanf("%d %d",
            &trains[i].departureHour,
            &trains[i].departureMinute);

        printf("Введите пункт прибытия: ");
        scanf("%49s", trains[i].arrivalPoint);

        printf("Введите время прибытия (часы минуты): ");
        scanf("%d %d",
            &trains[i].arrivalHour,
            &trains[i].arrivalMinute);

        if (trains[i].departureHour < 0 ||
            trains[i].departureHour > 23 ||
            trains[i].arrivalHour < 0 ||
            trains[i].arrivalHour > 23 ||
            trains[i].departureMinute < 0 ||
            trains[i].departureMinute > 59 ||
            trains[i].arrivalMinute < 0 ||
            trains[i].arrivalMinute > 59) {

            printf("Ошибка времени!\n");
            return 1;
        }
    }

    printf("\nПоезда, время в пути которых превышает 7 часов 20 минут:\n");

    // Поиск подходящих поездов
    for (i = 0; i < n; i++) {

        if (travelTime(trains[i]) > 7 * 60 + 20) {

            printTrain(trains[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Подходящих поездов не найдено.\n");
    }

    return 0;
}

// Функция вычисления времени в пути
int travelTime(Train t) {

    int departure =
        t.departureHour * 60 + t.departureMinute;

    int arrival =
        t.arrivalHour * 60 + t.arrivalMinute;

    int duration = arrival - departure;

    // Если поезд прибывает на следующие сутки
    if (duration < 0)
        duration += 24 * 60;

    return duration;
}

// Функция вывода информации о поезде
void printTrain(Train t) {

    printf("\nНомер поезда: %d\n", t.number);

    printf("Пункт отправления: %s\n",
        t.departurePoint);

    printf("Время отправления: %02d:%02d\n",
        t.departureHour,
        t.departureMinute);

    printf("Пункт прибытия: %s\n",
        t.arrivalPoint);

    printf("Время прибытия: %02d:%02d\n",
        t.arrivalHour,
        t.arrivalMinute);

    int duration = travelTime(t);

    printf("Время в пути: %d часов %d минут\n",
        duration / 60, duration % 60);
}
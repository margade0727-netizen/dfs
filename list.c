#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, int x)
{
	Elm *new_node;
  new_node = (Elm *)malloc(sizeof(Elm));
  new_node->x = x;
  if(p->head == NULL){ //list hooson bvl
    p->head = new_node;
    p->tail = new_node;
  } else {
      p->tail->next = new_node;
      p->tail = new_node;
  }
  new_node->next = NULL;
  p->len++;
}
/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, int x)
{
	Elm *new_node;
  new_node = (Elm *)malloc(sizeof(Elm));
  new_node->x = x;
  if(p->head == NULL){ //list hooson bvl
    p->head = new_node;
    p->tail = new_node;
    new_node->next = NULL;
  } else {
    Elm *temp = p->head;
    p->head = new_node;
    p->head->next=temp;
  }
  p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, int x, int pos)
{
    /* Энд оруулах үйлдлийг хийнэ үү */
    if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }
    else {
        Elm *new_node;
        new_node = (Elm *)malloc(sizeof(Elm));
        new_node->x = x;

        Elm *current = p->head;
        for (int i = 0; i < pos - 1; i++) {
            current = current->next;
        }

        new_node->next = current->next;
        current->next = new_node;

        p->len++;
    }
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
    /* Энд гаргах үйлдлийг хийнэ үү */
    if (p->head == NULL) {
        return;
    }
    Elm *temp = p->head;
    p->head = p->head->next;
    free(temp);
    p->len--;
    if (p->head == NULL) {
        p->tail = NULL;
    }
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
    /* Энд гаргах үйлдлийг хийнэ үү */
    if (p->head == NULL) {
        return;
    }
    if (p->head == p->tail) {
        free(p->head);
        p->head = NULL;
        p->tail = NULL;
        p->len = 0;
        return;
    }
    Elm *current = p->head;
    for (int i = 0; i < p->len - 2; i++) {
        current = current->next;
    }
    free(p->tail);
    p->tail = current;
    p->tail->next = NULL;

    p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
    /* Энд гаргах үйлдлийг хийнэ үү */
    if (p->head == NULL || pos < 0 || pos >= p->len) {
        return;
    }
    if (pos == 0) {
        l_pop_front(p);
        return;
    }
    Elm *current = p->head;
    for (int i = 0; i < pos - 1; i++) {
        current = current->next;
    }
    Elm *temp = current->next;
    current->next = temp->next;
    if (temp == p->tail) {
        p->tail = current;
    }
    free(temp);
    p->len--;
}
/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
    /* Энд хэвлэх үйлдлийг хийнэ үү */
    Elm *current = p->head;

    while (current != NULL) {
        printf("%d ", current->x);
        current = current->next;
    }
    printf("\n");
}

/*
  p-ийн зааж буй List-с x тоог хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, int x)
{
    Elm *current = p->head;
    while (current != NULL) {
        if (current->x == x) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

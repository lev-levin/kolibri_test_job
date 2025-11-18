#ifndef DWPRIVATE_ID_H
#define DWPRIVATE_ID_H

/*Класс для идентификации контейнера вспомогательных объектов отладки (зависит от платформы)*/
class CDWPrivate_Id {
public:
  /*Определение идентификатора контейнера объектов отладки*/
  static unsigned long long GetDWPrivateId();
  /*Проверка на совпадение идентификатора контейнера вспомогательных объектов отладки*/
  bool operator==(unsigned long long Id) { return (Id == GetDWPrivateId()); }
};

#endif // DWPRIVATE_ID_H

/**
  * @file   main_cpp.h
  * @brief  Файл-мост содержит объявления функций без использования C++
  *			Предназначен для обеспечения возможности вызова в *.c файлах функций из
  *			исходных файлов с расширением *.cpp
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_CPP_H_
#define __MAIN_CPP_H_


/* Includes ------------------------------------------------------------------*/


/* Defines -------------------------------------------------------------------*/


/* Variables -----------------------------------------------------------------*/


/* Functions ------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

void tasks_start(void);
void tasks_loop(void);
void tasks_stop(void);


#ifdef __cplusplus
}
#endif


#endif /* __MAIN_CPP_H_ */

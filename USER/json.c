#include "json.h"
#include "cjson.h"
#include "oled.h"
#include "wifiinit.h"
#include "string.h"
#include "stdio.h"

uint8_t t1n = 0, t2n = 0, t3n = 0;
uint16_t n = 0, t1 = 0, t2 = 0, t3 = 0;
uint8_t oled_buffer_array[100] = {0};

void json_analysis_and_display_time()
{
  cJSON* cjson_f = NULL;
  cJSON* cjson_num = NULL;
  cJSON* cjson_t1 = NULL;
  cJSON* cjson_t1n = NULL;
  cJSON* cjson_t2 = NULL;
  cJSON* cjson_t2n = NULL;
  cJSON* cjson_t3 = NULL;
  cJSON* cjson_t3n = NULL;
  cjson_f = cJSON_Parse((char*)esp_get_time_json_string); //转为标准JSON格式
  cjson_num = cJSON_GetObjectItem(cjson_f, "n");
  n = cjson_num->valueint;
  if(n == 2)
  {
    cjson_t1 = cJSON_GetObjectItem(cjson_f, "t1");
    t1 = cjson_t1->valueint;
    cjson_t1n = cJSON_GetObjectItem(cjson_f, "t1n");
    t1n = cjson_t1n->valueint;
    cjson_t2 = cJSON_GetObjectItem(cjson_f, "t2");
    t2 = cjson_t2->valueint;
    cjson_t2n = cJSON_GetObjectItem(cjson_f, "t2n");
    t2n = cjson_t2n->valueint;
    memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
    sprintf((char*)oled_buffer_array, "> %02d:%02d - %02d", t1/100, t1%100, t1n);
    OLED_ShowStr(0, 20, oled_buffer_array, 1);
    memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
    sprintf((char*)oled_buffer_array, "> %02d:%02d - %02d", t2/100, t2%100, t2n);
    OLED_ShowStr(0, 30, oled_buffer_array, 1);
    OLED_AreaClear(0, 40, 128, 10);
  }
  else if(n == 3)
  {
    cjson_t1 = cJSON_GetObjectItem(cjson_f, "t1");
    t1 = cjson_t1->valueint;
    cjson_t1n = cJSON_GetObjectItem(cjson_f, "t1n");
    t1n = cjson_t1n->valueint;
    cjson_t2 = cJSON_GetObjectItem(cjson_f, "t2");
    t2 = cjson_t2->valueint;
    cjson_t2n = cJSON_GetObjectItem(cjson_f, "t2n");
    t2n = cjson_t2n->valueint;
    cjson_t3 = cJSON_GetObjectItem(cjson_f, "t3");
    t3 = cjson_t3->valueint;
    cjson_t3n = cJSON_GetObjectItem(cjson_f, "t3n");
    t3n = cjson_t3n->valueint;
    memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
    sprintf((char*)oled_buffer_array, "> %02d:%02d - %02d", t1/100, t1%100, t1n);
    OLED_ShowStr(0, 20, oled_buffer_array, 1);
    memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
    sprintf((char*)oled_buffer_array, "> %02d:%02d - %02d", t2/100, t2%100, t2n);
    OLED_ShowStr(0, 30, oled_buffer_array, 1);
    memset(oled_buffer_array, 0x00, sizeof(oled_buffer_array));
    sprintf((char*)oled_buffer_array, "> %02d:%02d - %02d", t3/100, t3%100, t3n);
    OLED_ShowStr(0, 40, oled_buffer_array, 1);
//		memset(esp_get_time_json_string, 0x00, sizeof(esp_get_time_json_string));          //许治国添加
  }
//	HAL_GPIO_TogglePin(test_GPIO_Port,test_Pin);
    cJSON_Delete(cjson_f);//free(cjson_f);
//  cJSON_Delete(cjson_num);cJSON_free(cjson_num);
//  cJSON_Delete(cjson_t1);cJSON_free(cjson_t1);
//  cJSON_Delete(cjson_t1n);cJSON_free(cjson_t1n);
//  cJSON_Delete(cjson_t2);cJSON_free(cjson_t2);
//  cJSON_Delete(cjson_t2n);cJSON_free(cjson_t2n);
//  cJSON_Delete(cjson_t3);cJSON_free(cjson_t3);
//  cJSON_Delete(cjson_t3n);cJSON_free(cjson_t3n);

}


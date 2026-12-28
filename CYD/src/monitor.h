#pragma once
#include <esp_http_server.h>
#include "dashboard.h"
namespace Monitor {
static httpd_handle_t http=nullptr;
static portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
static Results::Reading snapshot;
static void publish(){
 portENTER_CRITICAL(&mux);Results::capture(snapshot);portEXIT_CRITICAL(&mux);
}
static esp_err_t readOnly(httpd_req_t *req){
 httpd_resp_set_hdr(req,"Cache-Control","no-store");
 httpd_resp_set_hdr(req,"X-Frame-Options","DENY");
 httpd_resp_set_hdr(req,"X-Content-Type-Options","nosniff");
 if(req->uri[1]==0){
  httpd_resp_set_type(req,"text/html; charset=utf-8");
  return httpd_resp_send(req,dashboard,sizeof dashboard-1);
 }
 httpd_resp_set_type(req,"application/json");
 Results::Reading r;
 portENTER_CRITICAL(&mux);r=snapshot;portEXIT_CRITICAL(&mux);
 char *data=(char*)malloc(12288);
 if(!data)return httpd_resp_send_500(req);
 Results::Json out{data,12288};
 esp_err_t res=out.make(r,millis())?httpd_resp_send(req,data,out.buf-data):httpd_resp_send_500(req);
 free(data);return res;
}
static void stop(){if(http){httpd_stop(http);http=nullptr;}}
static void tick(){
 if(http||Mesh::state!=Mesh::UP||UI::page==UI::Run||UI::pending)return;
 httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();
 cfg.stack_size=7168;cfg.core_id=0;cfg.task_priority=2;
 cfg.max_open_sockets=3;cfg.lru_purge_enable=true;cfg.recv_wait_timeout=2;cfg.send_wait_timeout=2;
 if(httpd_start(&http,&cfg)!=ESP_OK){http=nullptr;return;}
 httpd_uri_t u={};u.uri="/";u.method=HTTP_GET;u.handler=readOnly;
 if(httpd_register_uri_handler(http,&u)!=ESP_OK){stop();return;}
 u.uri="/api/live";if(httpd_register_uri_handler(http,&u)!=ESP_OK)stop();
}
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Message {
    char text[200];
    char date[30];
    void (*send)(struct Message*, const char* channel, const char* recipient);
} Message;

void get_current_date(char* buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d/%02d/%04d %02d:%02d:%02d",
            tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900,
            tm.tm_hour, tm.tm_min, tm.tm_sec);
}

typedef struct {
    Message base;
} TextMessage;

void send_text(Message* msg, const char* channel, const char* recipient) {
    printf("[Texto] Canal: %s | Destinatário: %s\n", channel, recipient);
    printf("Mensagem: %s\nData: %s\n\n", msg->text, msg->date);
}

typedef struct {
    Message base;
    char file[100];
    char format[10];
    int duration;
} VideoMessage;

void send_video(Message* msg, const char* channel, const char* recipient) {
    VideoMessage* v = (VideoMessage*)msg;
    printf("[Vídeo] Canal: %s | Destinatário: %s\n", channel, recipient);
    printf("Mensagem: %s\nArquivo: %s\nFormato: %s\nDuração: %d seg\nData: %s\n\n",
           v->base.text, v->file, v->format, v->duration, v->base.date);
}

typedef struct {
    Message base;
    char file[100];
    char format[10];
} PhotoMessage;

void send_photo(Message* msg, const char* channel, const char* recipient) {
    PhotoMessage* p = (PhotoMessage*)msg;
    printf("[Foto] Canal: %s | Destinatário: %s\n", channel, recipient);
    printf("Mensagem: %s\nArquivo: %s\nFormato: %s\nData: %s\n\n",
           p->base.text, p->file, p->format, p->base.date);
}

typedef struct {
    Message base;
    char file[100];
    char format[10];
} FileMessage;

void send_file(Message* msg, const char* channel, const char* recipient) {
    FileMessage* f = (FileMessage*)msg;
    printf("[Arquivo] Canal: %s | Destinatário: %s\n", channel, recipient);
    printf("Mensagem: %s\nArquivo: %s\nFormato: %s\nData: %s\n\n",
           f->base.text, f->file, f->format, f->base.date);
}

typedef struct {
    char name[20];
    int usesPhone;
} Channel;

TextMessage* create_text_message(const char* text) {
    TextMessage* msg = malloc(sizeof(TextMessage));
    strcpy(msg->base.text, text);
    get_current_date(msg->base.date);
    msg->base.send = send_text;
    return msg;
}

VideoMessage* create_video_message(const char* text, const char* file, const char* format, int duration) {
    VideoMessage* msg = malloc(sizeof(VideoMessage));
    strcpy(msg->base.text, text);
    get_current_date(msg->base.date);
    strcpy(msg->file, file);
    strcpy(msg->format, format);
    msg->duration = duration;
    msg->base.send = send_video;
    return msg;
}

PhotoMessage* create_photo_message(const char* text, const char* file, const char* format) {
    PhotoMessage* msg = malloc(sizeof(PhotoMessage));
    strcpy(msg->base.text, text);
    get_current_date(msg->base.date);
    strcpy(msg->file, file);
    strcpy(msg->format, format);
    msg->base.send = send_photo;
    return msg;
}

FileMessage* create_file_message(const char* text, const char* file, const char* format) {
    FileMessage* msg = malloc(sizeof(FileMessage));
    strcpy(msg->base.text, text);
    get_current_date(msg->base.date);
    strcpy(msg->file, file);
    strcpy(msg->format, format);
    msg->base.send = send_file;
    return msg;
}

void send_message(Channel channel, Message* msg, const char* recipient) {
    if (channel.usesPhone)
        printf("📱 Enviando por número (%s):\n", recipient);
    else
        printf("💬 Enviando por usuário (%s):\n", recipient);
    msg->send(msg, channel.name, recipient);
}

int main() {
    Channel whatsapp = {"WhatsApp", 1};
    Channel telegram_phone = {"Telegram", 1};
    Channel telegram_user = {"Telegram", 0};
    Channel facebook = {"Facebook", 0};
    Channel instagram = {"Instagram", 0};

    TextMessage* m1 = create_text_message("Olá! Essa é uma mensagem de texto.");
    VideoMessage* m2 = create_video_message("Veja este vídeo!", "video.mp4", "mp4", 12);
    PhotoMessage* m3 = create_photo_message("Aqui está a foto:", "imagem.jpg", "jpg");
    FileMessage* m4 = create_file_message("Segue o documento:", "arquivo.pdf", "pdf");

    send_message(whatsapp, (Message*)m1, "+5511988887777");
    send_message(telegram_phone, (Message*)m2, "+5511999995555");
    send_message(facebook, (Message*)m3, "joao.silva");
    send_message(instagram, (Message*)m4, "empresa_store");
    send_message(telegram_user, (Message*)m1, "usuario_telegram");

    free(m1);
    free(m2);
    free(m3);
    free(m4);

    return 0;
}

#include <stdio.h>
#include <pthread.h>

char log_buffer[50];
int log_index = 0;

void *write_log(void *arg)
{
    char thread_id = *(char *)arg;

    for (int i = 0; i < 5; i++) {
        int position = log_index;          // read current index
        log_buffer[position] = thread_id;  // write thread ID
        log_index++;                       // increment index
    }

    return NULL;
}

int main(void)
{
    pthread_t thread1, thread2, thread3;
    char id1 = '1', id2 = '2', id3 = '3';

    pthread_create(&thread1, NULL, write_log, &id1);
    pthread_create(&thread2, NULL, write_log, &id2);
    pthread_create(&thread3, NULL, write_log, &id3);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("Final log_buffer: ");
    for (int i = 0; i < 15; i++) {
        // '_' represents an unwritten/empty slot
        putchar(log_buffer[i] == '\0' ? '_' : log_buffer[i]);
    }
    putchar('\n');

    printf("Final log_index: %d\n", log_index);

    return 0;
}
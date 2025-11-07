#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

pthread_mutex_t lock1, lock2;
int data1 = 0, data2 = 0;

void* threadB(void* args) {

	pthread_mutex_lock(&lock2);
	printf("Thread B locked lock2\n");
	sleep(1);
	printf("Thread B trying to accquire lock lock1\n");

	struct timespec ts;
	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_sec += 2;

	if (pthread_mutex_timedlock(&lock1, &ts) == ETIMEDOUT) {
		printf("Thread B: timeout when locking lock1 -> avoid deadlock\n");
	} else {
		printf("Thread B locked lock2\n");
		pthread_mutex_unlock(&lock1);	
	}
	pthread_mutex_unlock(&lock2);	
	return NULL;
}

void* threadA(void* args) {
	pthread_mutex_lock(&lock1);
	printf("Thread A locked lock1\n");
	sleep(1);
	printf("Thread A trying to accquire lock lock2\n");

	struct timespec ts;
	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_sec += 2;

	if (pthread_mutex_timedlock(&lock2, &ts) == ETIMEDOUT) {
		printf("Thread A: timeout when locking lock2 -> avoid deadlock\n");
	} else {
		printf("Thread A locked lock2\n");
		pthread_mutex_unlock(&lock2);	
	}
	pthread_mutex_unlock(&lock1);	
	return NULL;
}

int main() {
	pthread_t t1, t2;

	pthread_mutex_init(&lock1, NULL);
	pthread_mutex_init(&lock2, NULL);

	pthread_create(&t1, NULL, threadA, NULL);
	pthread_create(&t2, NULL, threadB, NULL);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	pthread_mutex_destroy(&lock1);
	pthread_mutex_destroy(&lock2);
		
	printf("All thread are done");
	
	return 0;
}

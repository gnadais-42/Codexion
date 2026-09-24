#include "../codexion.h"

int create_request(t_dongle *dongle, t_coder *coder)
{
    t_request   r;
    int         success;

    r.coder_id = coder->id;
    r.deadline = get_last_compiled(coder) + coder->sim->data.t_burnout;
    r.time_of_creation = get_time_ms();
    pthread_mutex_lock(&dongle->mutex);
    success = heap_insert(&dongle->heap, r);
    pthread_cond_broadcast(&dongle->cond);
    pthread_mutex_unlock(&dongle->mutex);
    return (success);
}

void set_last_used(t_dongle *dongle)
{
    long    time;

    time = get_time_ms();
    dongle->last_used = time;
}

int is_first_in_heap(t_dongle *dongle, int coder_id)
{
    return (heap_peek(&dongle->heap).coder_id == coder_id);
}

void get_dongle_order(t_coder *coder, t_dongle **first, t_dongle **second)
{
    if (coder->left < coder->right)
    {
        *first = coder->left;
        *second = coder->right;
    }
    else
    {
        *first = coder->right;
        *second = coder->left;
    }
}
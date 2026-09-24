#include "../codexion.h"
 
static int  dongle_off_cooldown(t_dongle *dongle, long cooldown);
static int  acquire_dongle(t_dongle *dongle, t_sim *sim, int coder_id);
static int  acquire_one(t_dongle *dongle, t_coder *coder);
 
static int  dongle_off_cooldown(t_dongle *dongle, long cooldown)
{
    long    curr;
 
    if (dongle->last_used == 0)
        return (1);
    curr = get_time_ms();
    return (curr - dongle->last_used >= cooldown);
}
 
static int acquire_dongle(t_dongle *dongle, t_sim *sim, int coder_id)
{
    pthread_mutex_lock(&dongle->mutex);
    while (!sim_stopped(sim))
    {
        if (!is_first_in_heap(dongle, coder_id))
            cond_wait(&dongle->cond, &dongle->mutex, sim->data.t_compile);
        else if (!dongle_off_cooldown(dongle, sim->data.d_cooldown))
            cond_wait(&dongle->cond, &dongle->mutex,
                sim->data.d_cooldown - (get_time_ms() - dongle->last_used));
        else
            break ;
    }
    if (sim_stopped(sim))
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    return (1);
}
 
static int acquire_one(t_dongle *dongle, t_coder *coder)
{
    if (!create_request(dongle, coder))
        return (0);
    if (!acquire_dongle(dongle, coder->sim, coder->id))
        return (0);
    print_message(coder->sim, coder, "has taken a dongle");
    return (1);
}
 
int acquire_dongles(t_coder *coder)
{
    t_dongle    *first;
    t_dongle    *second;
 
    get_dongle_order(coder, &first, &second);
    if (!acquire_one(first, coder))
        return (0);
    if (first == second)
        return (1);
    if (!acquire_one(second, coder))
    {
        pthread_mutex_unlock(&first->mutex);
        return (0);
    }
    return (1);
}
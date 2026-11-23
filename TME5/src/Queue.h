#pragma once

#include <mutex>
#include <deque>
#include <cstddef>

namespace pr {

// File bornée de T*, thread safe mais non bloquante : pop rend nullptr si la file est vide,
// push rend false si elle est pleine. Le producteur alloue l'objet, le consommateur qui le
// retire le libère, la file libère à sa destruction ce que personne n'a retiré. Pas de nullptr dedans.
// À compléter (TD5) : condition variable, attente bloquante, setBlocking.
template <typename T>
class Queue {
    std::deque<T*> queue_;
    size_t capacity_;
    std::mutex m;
    //on creer une condition
    bool blocking_=true;
    std::condition_variable cond;
public:
    explicit Queue(size_t capacity) : capacity_(capacity) {}

    void setBlocking(bool blocking){
        std::unique_lock lock(m);
        blocking_ = blocking;
        cond.notify_all()

    }
    bool push(T* value) {
        std::unique_lock lock(m);
        cond.wait(lock,[this](){return queue_.size()<capacity_ || !blocking_});
        if (queue_.size() == capacity_) {
            return false;
        }
        queue_.push_back(value);
        cond.notify_all();
        return true;
    }

    T* pop() {
        std::unique_lock lock(m);
        cond.wait(lock,[this](){ return queue_.size()>0 || !blocking});
        if (queue_.empty()) {
            return nullptr;
        }
        T* value = queue_.front();
        queue_.pop_front();
        cond.notify_all();
        return value;
    }

    ~Queue() {
        for (T* p : queue_) delete p;
    }
};

} // namespace pr

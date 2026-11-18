#include "Tasks.h"
#include "util/ImageUtils.h"
#include "util/thread_timer.h"
#include <thread>
#include <sstream>

namespace pr {
void treatImage(FileQueue& fileQueue, const std::filesystem::path& outputFolder) {
    pr::thread_timer timer;
    while (true) {
        std::filesystem::path file = fileQueue.pop();
        if (file == FILE_POISON) break;
        QImage original = loadImage(file);
        if (!original.isNull()) {
            QImage resized = resizeImage(original);
            saveImage(resized, outputFolder / file.filename());
        }
    }
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (treatImage): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void reader(FileQueue& fileQueue, ImageTaskQueue& imageQueue) {
    pr::thread_timer timer;
    // Q4 : compléter la boucle de cette étape.DONE
    while (true) {
        std::filesystem::path file = fileQueue.pop();
        if (file == FILE_POISON) break;
        QImage original = loadImage(file);
        if (!original.isNull()) {
            //creer le pointeur TaskData qu'on va push dans la file 
            TaskData* task = new TaskData{original, file.filename()};  
            imageQueue.push(task);
        }
    }
    (void)fileQueue;
    (void)imageQueue;
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (reader): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void resizer(ImageTaskQueue& imageQueue, ImageTaskQueue& resizedQueue) {
    pr::thread_timer timer;
    // Q4 : compléter la boucle de cette étape.
    while (true) {
        //recupere le pointeur TaskData
        TaskData* image=imageQueue.pop();
        if (image == TASK_POISON) break;
        if (!image->image.isNull()) {
            image->image=resizeImage(image->image);

        resizedQueue.push(image);
        }
    }
    (void)imageQueue;
    (void)resizedQueue;
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (resizer): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void saver(ImageTaskQueue& resizedQueue, const std::filesystem::path& outputFolder) {
    pr::thread_timer timer;
    // Q4 : compléter la boucle de cette étape.
    while (true) {
        TaskData* resized = resizedQueue.pop();
        if (resized == TASK_POISON) break;
        if (!resized->image.isNull()) {
            saveImage(resized->image, outputFolder / resized->filename);
        }
    }
    (void)resizedQueue;
    (void)outputFolder;
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (saver): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

} // namespace pr

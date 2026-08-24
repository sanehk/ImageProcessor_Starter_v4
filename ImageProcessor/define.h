#pragma once

// 비정상적으로 많은 OS 스레드가 생성되지 않도록 실행 상한을 고정한다.
static constexpr unsigned int MAX_THREAD_COUNT = 16;

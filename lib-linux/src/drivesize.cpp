/**
 * @file drivesize.cpp
 *
 */
/* Copyright (C) 2026 by Arjan van Vught mailto:info@gd32-dmx.org
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include <cstdint>
#include <cstdio>
#include <sys/statvfs.h>

void DriveSize(const char* path, uint32_t& total_bytes, uint32_t& free_bytes) {
    struct statvfs stat;

    // Fetch filesystem statistics
    if (statvfs(path, &stat) != 0) {
        perror("statvfs() error");
        return;
    }

    // Use f_frsize (fragment size) as the block size multiplier
    auto block_size = stat.f_frsize;

    // Calculate free space
    auto total_free_bytes = stat.f_bfree * block_size;
    auto user_available_bytes = stat.f_bavail * block_size;

    printf("Directory path: %s\n", path);
    printf("Total free space: %lu bytes\n", total_free_bytes);
    printf("Available to user: %lu bytes\n", user_available_bytes);

    total_bytes = static_cast<uint32_t>(user_available_bytes);
    free_bytes = static_cast<uint32_t>(total_free_bytes);
}

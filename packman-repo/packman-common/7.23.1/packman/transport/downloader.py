import threading
import logging
from queue import Queue
from packman._vendor import requests
from packman import progress
from packman import errors
import packman.version


USER_AGENT = "packman/%s" % packman.version.PRODUCT_VERSION
logger = logging.getLogger("packman.transport.ranger")


def write_to_file(result_queue, file, size, bar):
    bytes_to_write = size
    while bytes_to_write > 0:
        start_byte, chunk = result_queue.get()
        if start_byte == -1:
            break  # exception raised during downloading
        file.seek(start_byte)
        file.write(chunk)
        size = len(chunk)
        bytes_to_write -= size
        bar(size)


class ThreadedDownloader:
    def __init__(self, num_threads, retry_count=2, timeout=60):
        self._num_threads = num_threads
        self._timeout = timeout
        self._retry_count = retry_count

    def download_chunk(self, url, start_byte, end_byte, result_queue, bar, event: threading.Event):
        headers = {"Range": f"bytes={start_byte}-{end_byte}", "User-Agent": USER_AGENT}
        response = requests.get(url, headers=headers, stream=True, timeout=self._timeout)
        if not response.ok:
            result_queue.put((-1, None))  # signal via the queue
            logger.error(
                f"Server returned error {response.status_code} with message '{response.text.strip()}'"
            )
            bar.terminate_with_exception(
                errors.PackmanError("Server responded with error during download")
            )
            return

        start = start_byte
        # Found that 1 MB chunks for downloading was a sweet spot,
        # most likely because that's good for the file writing
        for data in response.iter_content(chunk_size=1024 * 1024):
            if event.is_set():
                return
            if data:
                result_queue.put((start, data))
                start += len(data)

    def download_file(self, url, file_size, target_file):
        bytes_per_thread = file_size // self._num_threads

        result_queue = Queue()
        event = threading.Event()
        threads = []

        with progress.ProgressPercentage(
            f"Downloading with {self._num_threads} threads from {url}", file_size
        ) as bar:
            try:
                for i in range(self._num_threads):
                    start_byte = i * bytes_per_thread
                    # end byte is inclusive, so need to reduce by one when calculating
                    if i == (self._num_threads - 1):
                        end_byte = file_size - 1
                    else:
                        end_byte = (i + 1) * bytes_per_thread - 1

                    thread = threading.Thread(
                        target=self.download_chunk,
                        args=(url, start_byte, end_byte, result_queue, bar, event),
                    )
                    threads.append(thread)

                # Start all download threads
                for thread in threads:
                    thread.start()

                # Create a thread for writing to the file
                write_thread = threading.Thread(
                    target=write_to_file, args=(result_queue, target_file, file_size, bar)
                )
                write_thread.start()

                # Wait for all download threads to finish
                for thread in threads:
                    thread.join()

                # Wait for the write thread to finish
                write_thread.join()
            except (KeyboardInterrupt, SystemExit):
                # signal queue for writer thread
                result_queue.put((-1, None))
                # signal download threads
                event.set()
                raise

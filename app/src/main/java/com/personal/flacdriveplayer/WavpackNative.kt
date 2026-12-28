package com.personal.flacdriveplayer

object WavpackNative {
    init {
        System.loadLibrary("wavpack_jni")
    }

    external fun openFile(path: String): Long
    external fun getFormat(handle: Long): IntArray?
    external fun readPcm(handle: Long, outPcm: ByteArray): Int
    external fun close(handle: Long)
}

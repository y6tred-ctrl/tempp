#include <jni.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wavpack.h>

typedef struct {
    WavpackContext *ctx;
    int sample_rate;
    int channels;
    int bits_per_sample;
    int bytes_per_sample;
    int32_t *sample_buf;
    int max_samples;
    int eof;
} WvDecoder;

static void pack_samples_le(const int32_t *src, uint8_t *dst, int samples, int channels, int bps) {
    int total = samples * channels;
    if (bps == 2) {
        int16_t *out = (int16_t *) dst;
        for (int i = 0; i < total; i++) {
            int32_t v = src[i];
            if (v > 32767) v = 32767;
            if (v < -32768) v = -32768;
            out[i] = (int16_t) v;
        }
    } else if (bps == 3) {
        for (int i = 0; i < total; i++) {
            int32_t v = src[i];
            if (v > 8388607) v = 8388607;
            if (v < -8388608) v = -8388608;
            dst[i * 3 + 0] = (uint8_t) (v & 0xFF);
            dst[i * 3 + 1] = (uint8_t) ((v >> 8) & 0xFF);
            dst[i * 3 + 2] = (uint8_t) ((v >> 16) & 0xFF);
        }
    } else {
        int32_t *out = (int32_t *) dst;
        for (int i = 0; i < total; i++) {
            out[i] = src[i];
        }
    }
}

JNIEXPORT jlong JNICALL
Java_com_personal_flacdriveplayer_WavpackNative_openFile(JNIEnv *env, jobject thiz, jstring path_jstr) {
    const char *path = (*env)->GetStringUTFChars(env, path_jstr, NULL);
    if (!path) return 0;

    char err[256] = {0};
    WavpackContext *ctx = WavpackOpenFileInput(path, err, OPEN_2CH_MAX | OPEN_NORMALIZE, 0);
    (*env)->ReleaseStringUTFChars(env, path_jstr, path);
    if (!ctx) return 0;

    int bps = WavpackGetBytesPerSample(ctx);
    int ch = WavpackGetNumChannels(ctx);
    int sr = WavpackGetSampleRate(ctx);
    if (bps <= 0 || ch <= 0 || sr <= 0) {
        WavpackCloseFile(ctx);
        return 0;
    }

    WvDecoder *dec = (WvDecoder *) calloc(1, sizeof(WvDecoder));
    if (!dec) {
        WavpackCloseFile(ctx);
        return 0;
    }

    dec->ctx = ctx;
    dec->sample_rate = sr;
    dec->channels = ch;
    dec->bytes_per_sample = bps;
    dec->bits_per_sample = WavpackGetBitsPerSample(ctx);
    dec->max_samples = 4096;
    dec->sample_buf = (int32_t *) malloc((size_t) dec->max_samples * (size_t) ch * sizeof(int32_t));
    if (!dec->sample_buf) {
        WavpackCloseFile(ctx);
        free(dec);
        return 0;
    }
    return (jlong) (intptr_t) dec;
}

JNIEXPORT jintArray JNICALL
Java_com_personal_flacdriveplayer_WavpackNative_getFormat(JNIEnv *env, jobject thiz, jlong handle_ptr) {
    WvDecoder *dec = (WvDecoder *) (intptr_t) handle_ptr;
    if (!dec) return NULL;
    jint vals[3] = { dec->sample_rate, dec->channels, dec->bytes_per_sample };
    jintArray arr = (*env)->NewIntArray(env, 3);
    if (arr) (*env)->SetIntArrayRegion(env, arr, 0, 3, vals);
    return arr;
}

JNIEXPORT jint JNICALL
Java_com_personal_flacdriveplayer_WavpackNative_readPcm(
        JNIEnv *env, jobject thiz, jlong handle_ptr, jbyteArray out_pcm) {
    WvDecoder *dec = (WvDecoder *) (intptr_t) handle_ptr;
    if (!dec || !dec->ctx) return -1;
    if (dec->eof) return 0;

    jsize cap = (*env)->GetArrayLength(env, out_pcm);
    int frame_bytes = dec->channels * dec->bytes_per_sample;
    if (frame_bytes <= 0 || cap < frame_bytes) return -1;

    int max_frames = cap / frame_bytes;
    if (max_frames > dec->max_samples) max_frames = dec->max_samples;

    uint32_t unpacked = WavpackUnpackSamples(dec->ctx, dec->sample_buf, (uint32_t) max_frames);
    if (unpacked == 0) {
        dec->eof = 1;
        return 0;
    }

    int out_bytes = (int) unpacked * frame_bytes;
    uint8_t *tmp = (uint8_t *) malloc((size_t) out_bytes);
    if (!tmp) return -1;

    pack_samples_le(dec->sample_buf, tmp, (int) unpacked, dec->channels, dec->bytes_per_sample);
    (*env)->SetByteArrayRegion(env, out_pcm, 0, out_bytes, (const jbyte *) tmp);
    free(tmp);
    return out_bytes;
}

JNIEXPORT void JNICALL
Java_com_personal_flacdriveplayer_WavpackNative_close(JNIEnv *env, jobject thiz, jlong handle_ptr) {
    WvDecoder *dec = (WvDecoder *) (intptr_t) handle_ptr;
    if (!dec) return;
    if (dec->ctx) WavpackCloseFile(dec->ctx);
    free(dec->sample_buf);
    free(dec);
}

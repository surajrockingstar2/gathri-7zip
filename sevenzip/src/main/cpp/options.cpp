#include <jni.h>

#include "Common/MyWindows.h"
#include "7zip/Archive/IArchive.h"

// Option names and values are plain English letters, so widening each character is enough.
static BSTR ToBstr(JNIEnv *env, jstring text) {
    const jsize length = env->GetStringLength(text);
    const jchar *chars = env->GetStringChars(text, NULL);
    if (!chars) return NULL;
    BSTR result = SysAllocStringLen(NULL, (UINT)length);
    if (result) {
        for (jsize i = 0; i < length; i++) result[i] = (wchar_t)chars[i];
        result[length] = 0;
    }
    env->ReleaseStringChars(text, chars);
    return result;
}

extern "C" JNIEXPORT jint JNICALL
Java_app_gathri_sevenzip_ArchiveOptions_set(JNIEnv *env, jclass, jobject archive, jobjectArray names, jobjectArray values) {
    const jsize count = env->GetArrayLength(names);
    const jsize MAX = 16;
    if (count > MAX) return E_INVALIDARG;

    // Declared in OutArchiveImpl, the parent of the class for each format.
    jfieldID field = env->GetFieldID(env->GetObjectClass(archive), "sevenZipArchiveInstance", "J");
    if (!field) return E_FAIL; // The Java exception is already on its way.
    IUnknown *instance = (IUnknown *)(size_t)env->GetLongField(archive, field);
    if (!instance) return E_FAIL;

    ISetProperties *target = NULL;
    HRESULT result = instance->QueryInterface(IID_ISetProperties, (void **)&target);
    if (result != S_OK) return result;

    BSTR allNames[MAX] = {};
    PROPVARIANT allValues[MAX] = {}; // Zero is VT_EMPTY.
    for (jsize i = 0; i < count && result == S_OK; i++) {
        jstring name = (jstring)env->GetObjectArrayElement(names, i);
        jstring value = (jstring)env->GetObjectArrayElement(values, i);
        allNames[i] = ToBstr(env, name);
        if (!allNames[i]) result = E_OUTOFMEMORY;
        if (value) {
            allValues[i].bstrVal = ToBstr(env, value);
            if (allValues[i].bstrVal) allValues[i].vt = VT_BSTR; else result = E_OUTOFMEMORY;
        }
        env->DeleteLocalRef(name);
        env->DeleteLocalRef(value);
    }
    if (result == S_OK) result = target->SetProperties((const wchar_t *const *)allNames, allValues, (UInt32)count);
    for (jsize i = 0; i < count; i++) {
        SysFreeString(allNames[i]);
        if (allValues[i].vt == VT_BSTR) SysFreeString(allValues[i].bstrVal);
    }
    target->Release();
    return result;
}

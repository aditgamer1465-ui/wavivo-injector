package com.werse.overlay

object NativeBridge {
    init {
        System.loadLibrary("werse_overlay")
    }

    external fun isOffsetsReady(): Boolean
    external fun checkTargetGate(pid: Int, path: String): String
}

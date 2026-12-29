package app.gathri.sevenzip;

/** Options the engine has but its Java half leaves out: the method, AES for ZIP, and a memory limit. */
public final class ArchiveOptions {
    private ArchiveOptions() {}

    /**
     * Replaces all options, with names and values as in the "-m" switches of the 7z program.
     *
     * @param archive an open OutArchiveImpl
     * @param values  null for a switch without a value, such as "x9"
     * @return 0, or the engine's error code
     */
    public static native int set(Object archive, String[] names, String[] values);
}

// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_AUDIOCOMPAT_H
#define CHIAKI_AUDIOCOMPAT_H

/*
 * Thin wrappers around the audio output APIs, which differ between Qt 5
 * (QAudioDeviceInfo, QAudioOutput) and Qt 6 (QAudioDevice, QMediaDevices, QAudioSink).
 */

#include <QtGlobal>
#include <QAudioFormat>
#include <QList>
#include <QString>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioDevice>
#include <QAudioSink>
#include <QMediaDevices>

typedef QAudioDevice CompatAudioDevice;
typedef QAudioSink CompatAudioSink;

static inline QList<CompatAudioDevice> CompatAudioOutputDevices() { return QMediaDevices::audioOutputs(); }
static inline CompatAudioDevice CompatDefaultAudioOutputDevice() { return QMediaDevices::defaultAudioOutput(); }
static inline QString CompatAudioDeviceName(const CompatAudioDevice &device) { return device.description(); }
static inline void CompatAudioFormatSetInt16(QAudioFormat &format) { format.setSampleFormat(QAudioFormat::Int16); }
#else
#include <QAudioDeviceInfo>
#include <QAudioOutput>

typedef QAudioDeviceInfo CompatAudioDevice;
typedef QAudioOutput CompatAudioSink;

static inline QList<CompatAudioDevice> CompatAudioOutputDevices() { return QAudioDeviceInfo::availableDevices(QAudio::AudioOutput); }
static inline CompatAudioDevice CompatDefaultAudioOutputDevice() { return QAudioDeviceInfo::defaultOutputDevice(); }
static inline QString CompatAudioDeviceName(const CompatAudioDevice &device) { return device.deviceName(); }
static inline void CompatAudioFormatSetInt16(QAudioFormat &format)
{
	format.setSampleSize(16);
	format.setCodec("audio/pcm");
	format.setSampleType(QAudioFormat::SignedInt);
}
#endif

#endif // CHIAKI_AUDIOCOMPAT_H

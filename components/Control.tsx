import React, { useState, useCallback, useEffect } from "react";
import { View, StyleSheet, useColorScheme, Alert, GestureResponderEvent, TouchableOpacity, Pressable } from "react-native";
import { Ionicons } from "@expo/vector-icons";
import * as Haptics from 'expo-haptics';
import { ThemedButton } from "./ThemedButton";
import { ThemedText } from "./ThemedText";
import { useBluetooth } from "@/contexts/BluetoothContext";
import { COMMANDS, PROTOCOL, SPEED_LEVELS, CONTROL_MODES } from "@/constants/Commands";

const ArrowButton = ({ 
    direction, 
    onPressIn, 
    onPressOut, 
    isDarkMode 
}: { 
    direction: 'up' | 'back' | 'forward' | 'down', 
    onPressIn: () => void, 
    onPressOut: () => void, 
    isDarkMode: boolean 
}) => {
    const [pressed, setPressed] = useState(false);

    return (
        <Pressable
            onPressIn={() => {
                setPressed(true);
                Haptics.impactAsync(Haptics.ImpactFeedbackStyle.Medium);
                onPressIn();
            }}
            onPressOut={() => {
                setPressed(false);
                Haptics.impactAsync(Haptics.ImpactFeedbackStyle.Light);
                onPressOut();
            }}
        >
            <Ionicons 
                name={`caret-${direction}-circle`} 
                size={96} 
                color={pressed ? (isDarkMode ? '#60A5FA' : '#3B82F6') : (isDarkMode ? 'white' : 'black')} 
            />
        </Pressable>
    );
};

export function Control() {
    const isDarkMode = useColorScheme() === 'dark';
    const { selectedDevice } = useBluetooth();
    const [selectedMode, setSelectedMode] = useState<'manual' | 'auto' | 'line'>('manual');
    const [currentSpeed, setCurrentSpeed] = useState<'LOW' | 'MEDIUM' | 'HIGH'>('MEDIUM');

    const sendCommand = useCallback(async (command: string) => {
        if (!selectedDevice) return;
        try {
            const formattedCommand = PROTOCOL.formatCommand(command);
            await selectedDevice.write(formattedCommand);
            console.log(`Command sent: ${formattedCommand}`);
        } catch (error) {
            console.error('Falha ao enviar comando:', error);
            Alert.alert('Erro', 'Falha ao enviar comando');
        }
    }, [selectedDevice]);

    const handleChangeMode = useCallback((mode: 'manual' | 'auto' | 'line') => {
        try {
            Haptics.notificationAsync(Haptics.NotificationFeedbackType.Success);
            
            switch (mode) {
                case 'manual':
                    sendCommand(COMMANDS.STOP);
                    break;
                case 'auto':
                    sendCommand(COMMANDS.AUTO_MODE);
                    break;
                case 'line':
                    sendCommand(COMMANDS.LINE_FOLLOW);
                    break;
            }
            setSelectedMode(mode);
        } catch (error) {
            console.error('Falha ao enviar comando:', error);
            Alert.alert('Erro', 'Falha ao enviar comando, verifique a conexão com o dispositivo');
        }
    }, [sendCommand]);

    const handleSpeedChange = useCallback((speed: 'LOW' | 'MEDIUM' | 'HIGH') => {
        Haptics.impactAsync(Haptics.ImpactFeedbackStyle.Medium);
        sendCommand(SPEED_LEVELS[speed].command);
        setCurrentSpeed(speed);
    }, [sendCommand]);

    useEffect(() => {
        if (!selectedDevice) return;
        setSelectedMode('manual');
        sendCommand(COMMANDS.STOP);
        sendCommand(COMMANDS.SPEED_MEDIUM);
        setCurrentSpeed('MEDIUM');
    }, [selectedDevice, sendCommand]);

    return (
        <View>
            <View style={styles.buttonGroup}>
                <ThemedButton title="Manual" color={selectedMode === 'manual' ? 'blue' : 'white'} onPress={() => handleChangeMode('manual')} />
                <ThemedButton title="Auto" color={selectedMode === 'auto' ? 'blue' : 'white'} onPress={() => handleChangeMode('auto')} />
                <ThemedButton title="Seguir Linha" color={selectedMode === 'line' ? 'blue' : 'white'} onPress={() => handleChangeMode('line')} />
            </View>
            {selectedMode === 'manual' && (
                <View style={styles.controlContainer}>
                    <View style={styles.row}>
                        <ArrowButton 
                            direction="up" 
                            isDarkMode={isDarkMode} 
                            onPressIn={() => sendCommand(COMMANDS.FORWARD)}
                            onPressOut={() => sendCommand(COMMANDS.STOP)}
                        />
                    </View>
                    <View style={[styles.row, { marginTop: 40, marginBottom: 40, justifyContent: 'space-between', width: '100%' }]}>
                        <ArrowButton 
                            direction="back" 
                            isDarkMode={isDarkMode} 
                            onPressIn={() => sendCommand(COMMANDS.LEFT)}
                            onPressOut={() => sendCommand(COMMANDS.STOP)}
                        />
                        <ArrowButton 
                            direction="forward" 
                            isDarkMode={isDarkMode} 
                            onPressIn={() => sendCommand(COMMANDS.RIGHT)}
                            onPressOut={() => sendCommand(COMMANDS.STOP)}
                        />
                    </View>
                    <View style={styles.row}>
                        <ArrowButton 
                            direction="down" 
                            isDarkMode={isDarkMode} 
                            onPressIn={() => sendCommand(COMMANDS.BACKWARD)}
                            onPressOut={() => sendCommand(COMMANDS.STOP)}
                        />
                    </View>
                </View>
            )}
            <View style={styles.speedControlContainer}>
                <ThemedText style={styles.speedControlText}>
                    Controle de Velocidade {currentSpeed === 'LOW' ? '(30%)' : currentSpeed === 'MEDIUM' ? '(60%)' : '(100%)'}
                </ThemedText>
                <View style={styles.buttonGroup}>
                    <ThemedButton 
                        title={SPEED_LEVELS.LOW.label} 
                        color={currentSpeed === 'LOW' ? '#3B82F6' : 'white'} 
                        onPress={() => handleSpeedChange('LOW')} 
                    />
                    <ThemedButton 
                        title={SPEED_LEVELS.MEDIUM.label} 
                        color={currentSpeed === 'MEDIUM' ? '#3B82F6' : 'white'} 
                        onPress={() => handleSpeedChange('MEDIUM')} 
                    />
                    <ThemedButton 
                        title={SPEED_LEVELS.HIGH.label} 
                        color={currentSpeed === 'HIGH' ? '#fb2c92' : 'white'} 
                        onPress={() => handleSpeedChange('HIGH')} 
                    />
                </View>
            </View>
        </View>
    );
}

const styles = StyleSheet.create({
    buttonGroup: {
        flexDirection: 'row',
        justifyContent: 'space-between',
        marginBottom: 12,
        gap: 8,
    },
    controlContainer: {
        alignItems: 'center',
        justifyContent: 'center',
        marginVertical: 20,
    },
    row: {
        flexDirection: 'row',
        justifyContent: 'center',
        alignItems: 'center',
    },
    speedControlContainer: {
        alignItems: 'center',
        justifyContent: 'center',
        marginVertical: 20,
        gap: 16,
    },
    speedControlText: {
        textAlign: 'center',
        fontSize: 20,
        color: '#fb2c92',
    },
});

<script setup>
import { Colors } from '@/constants';
import { colorString } from '@/utils';
</script>

<template>
    <div class="animation-node">
        <div class="color-preview preview-shape" tabindex="0" :style="{ backgroundColor: selectedColorString }">
            <div class="color-picker">
                <div class="color-option-list">
                    <div v-for="color in Object.values(Colors)" class="color-option preview-shape"
                        :style="{ backgroundColor: colorString(color) }" @click="$emit('selectColor', color)">
                    </div>
                </div>
                <input type="range" orient="vertical">
            </div>
        </div>
        <div class="animation-settings-block">
            <div>
                <span>Transition Type: </span>
                <select>
                    <option>Hold</option>
                    <option>Ease Out</option>
                </select>
            </div>
            <div>
                <span>Duration: </span>
                <input type="number">
            </div>
        </div>
        <div class="close-btn-container">
            <button @click="$emit('removeAnimationNode')" class="close-btn">X</button>
        </div>
    </div>
</template>

<script>
export default {
    data() {
        return {};
    },

    computed: {
        selectedColorString() { return colorString(this.color) },
        color() { return this.node?.color || Colors.RED }
    },

    props: {
        node: {
            required: true,
            type: Object
        }
    }
}
</script>

<style scoped>
input[type=range][orient=vertical] {
    writing-mode: vertical-lr;
    direction: rtl;
    appearance: slider-vertical;
    width: 16px;
    vertical-align: bottom;
    margin: 0 16px;
}

.animation-node {
    display: flex;
}

.color-preview {
    flex-basis: 25%;
    aspect-ratio: 1;
    position: relative;
}

.color-preview .color-picker {
    position: absolute;
    left: calc(100% + 8px);
    background-color: white;
    border: 1px solid lightgray;
    border-radius: 4px;
    padding: 8px;
    display: none;
}

.color-preview:focus .color-picker {
    display: flex;
}

.color-option-list {
    display: flex;
    flex-direction: column;
    width: 40px;
}

.color-option {
    margin-bottom: 8px;
}

.close-btn-container {
    display: flex;
    flex-grow: 1;
    justify-content: flex-end;
}

.close-btn {
    align-self: flex-start;
}
</style>
<script setup>
import { Colors, TransitionTypes } from '@/constants';
import { colorString } from '@/utils';

import AnimationNode from './AnimationNode.vue';
</script>

<template>
    <div class="animation-node-list">
        <AnimationNode v-for="(node, idx) in animationNodes" :node="node"
            @selectColor="color => selectColor(idx, color)" />
    </div>
    <div class="animation-preview preview-shape" :style="{ backgroundColor: colorString(previewColor) }"></div>
    <button @click="() => previewAnimation()">Preview Animation</button>
</template>

<script>
export default {
    data() {
        return {
            animationNodes: [
                {
                    color: Colors.RED,
                    transition: TransitionTypes.FADE_TO_NEXT,
                    transitionDuration: 1,
                    duration: 1
                },
                {
                    color: Colors.GREEN,
                    transition: TransitionTypes.HOLD,
                    transitionDuration: 1,
                    duration: 1
                },
                // {
                //     color: Colors.BLUE,
                //     transition: TransitionTypes.HOLD,
                //     transitionDuration: null,
                //     duration: 2
                // }
            ],
            previewColor: Colors.BLACK
        }
    },
    methods: {
        previewAnimation(initTime = Date.now() / 1000) {
            if (!this.animationNodes?.length) return;

            const currTime = Date.now() / 1000;
            const dt = currTime - initTime;

            let currAnimation = this.animationNodes[0];
            let nextAnimation = null;
            let currAnimationEnd = 0;
            let nodeDt = null;

            for (let i = 0; i < this.animationNodes.length; i++) {
                currAnimation = this.animationNodes[i];
                nextAnimation = this.animationNodes?.[i + 1] || null;
                currAnimationEnd += currAnimation.duration;

                if (dt <= currAnimationEnd) {
                    nodeDt = dt - currAnimationEnd + currAnimation.duration;
                    break;
                }
            }

            if (nodeDt === null) return;

            this.previewColor = currAnimation.transition.animation(nodeDt, currAnimation, nextAnimation);

            requestAnimationFrame(() => this.previewAnimation(initTime));
        },

        selectColor(idx, color) { this.animationNodes[idx].color = color; }
    }
};
</script>

<style scoped>
.animation-node-list {
    display: flex;
    flex-direction: column;
}

.animation-preview {
    aspect-ratio: 1;
    width: 33%;
}
</style>